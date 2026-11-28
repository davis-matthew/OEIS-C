/*
 * A380941  Decimal expansion of the middle vertex angle, in radians, in a
 *          disdyakis triacontahedron face.
 * https://oeis.org/A380941
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons, easy
 * Formula:   a(n) = n-th digit of arccos((17 - 4*A001622)/20) = Pi/4 +
 *            arctan((s-x)/(s+x)), where x = 3/4 - sqrt(5)/10 and s = sqrt(1 -
 *            x^2). The code uses binary fixed point: Newton iteration for the
 *            square roots and reciprocals, Machin's formula for Pi/4, and a
 *            bit-burst arctan series
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef uint32_t a941_l;

static const uint32_t a941_pw9[9] = {100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u, 1u};

/* fixed-point multiply: n limbs, top limb integer part */
static void a941_mul(a941_l *out, const a941_l *a, const a941_l *b, size_t n) {
    a941_l *pr = (a941_l *)calloc(2 * n + 1, sizeof(a941_l));
    for (size_t i = 0; i < n; i++) {
        uint64_t ai = a[i], c = 0;
        if (!ai) continue;
        for (size_t j = 0; j < n; j++) {
            uint64_t v = ai * b[j] + pr[i + j] + c;
            pr[i + j] = (a941_l)v;
            c = v >> 32;
        }
        pr[i + n] = (a941_l)c;
    }
    memcpy(out, pr + n - 1, n * sizeof(a941_l));
    free(pr);
}

/* out = (a * q) >> s bits, a fixed point (n limbs), q integer (nq limbs) */
static void a941_mulsh(a941_l *out, const a941_l *a, size_t n, const a941_l *q, size_t nq, size_t s) {
    size_t pl = n + nq;
    a941_l *pr = (a941_l *)calloc(pl + 1, sizeof(a941_l));
    for (size_t i = 0; i < n; i++) {
        uint64_t ai = a[i], c = 0;
        if (!ai) continue;
        for (size_t j = 0; j < nq; j++) {
            uint64_t v = ai * q[j] + pr[i + j] + c;
            pr[i + j] = (a941_l)v;
            c = v >> 32;
        }
        pr[i + nq] = (a941_l)c;
    }
    size_t w = s / 32;
    unsigned b = (unsigned)(s % 32);
    for (size_t i = 0; i < n; i++) {
        uint32_t lo = (i + w < pl) ? pr[i + w] : 0;
        uint32_t hi = (i + w + 1 < pl) ? pr[i + w + 1] : 0;
        out[i] = b ? ((lo >> b) | (hi << (32 - b))) : lo;
    }
    free(pr);
}

static void a941_imul(a941_l *out, const a941_l *a, size_t na, const a941_l *b, size_t nb) {
    memset(out, 0, (na + nb) * sizeof(a941_l));
    for (size_t i = 0; i < na; i++) {
        uint64_t ai = a[i], c = 0;
        for (size_t j = 0; j < nb; j++) {
            uint64_t v = ai * b[j] + out[i + j] + c;
            out[i + j] = (a941_l)v;
            c = v >> 32;
        }
        out[i + nb] = (a941_l)c;
    }
}

static void a941_add(a941_l *a, const a941_l *b, size_t nb, size_t n) {
    uint64_t c = 0;
    size_t i = 0;
    for (; i < nb; i++) { uint64_t s = (uint64_t)a[i] + b[i] + c; a[i] = (a941_l)s; c = s >> 32; }
    for (; i < n && c; i++) { uint64_t s = (uint64_t)a[i] + c; a[i] = (a941_l)s; c = s >> 32; }
}

static void a941_sub(a941_l *a, const a941_l *b, size_t nb, size_t n) {
    uint64_t br = 0;
    size_t i = 0;
    for (; i < nb; i++) { uint64_t s = (uint64_t)a[i] - b[i] - br; a[i] = (a941_l)s; br = (s >> 63) & 1; }
    for (; i < n && br; i++) { uint64_t s = (uint64_t)a[i] - br; a[i] = (a941_l)s; br = (s >> 63) & 1; }
}

static void a941_divs(a941_l *x, size_t len, uint32_t m) {
    uint64_t r = 0;
    for (size_t i = len; i > 0; i--) {
        uint64_t cur = (r << 32) | x[i - 1];
        x[i - 1] = (a941_l)(cur / m);
        r = cur % m;
    }
}

static void a941_muls(a941_l *x, size_t n, uint32_t m) {
    uint64_t c = 0;
    for (size_t i = 0; i < n; i++) {
        uint64_t v = (uint64_t)x[i] * m + c;
        x[i] = (a941_l)v;
        c = v >> 32;
    }
}

static size_t a941_top(const a941_l *x, size_t len) {
    while (len && !x[len - 1]) len--;
    return len;
}

static double a941_tod(const a941_l *x, size_t n) {
    return (double)x[n - 1] + (double)x[n - 2] / 4294967296.0 + (double)x[n - 3] / 18446744073709551616.0;
}

static void a941_setd(a941_l *x, size_t n, double v) {
    x[n - 1] = (a941_l)v;
    double f = (v - (double)x[n - 1]) * 4294967296.0;
    x[n - 2] = (a941_l)f;
    f = (f - (double)x[n - 2]) * 4294967296.0;
    x[n - 3] = (a941_l)f;
}

/* w = c - w (c integer) */
static void a941_cminus(a941_l *w, size_t k, uint32_t c) {
    uint64_t br = 0;
    for (size_t i = 0; i < k; i++) {
        uint64_t s = (uint64_t)(i == k - 1 ? c : 0) - w[i] - br;
        w[i] = (a941_l)s;
        br = (s >> 63) & 1;
    }
}

static void a941_shr1(a941_l *w, size_t k) {
    for (size_t i = 0; i < k; i++)
        w[i] = (w[i] >> 1) | (i + 1 < k ? (w[i + 1] << 31) : 0);
}

/* y = 1/d, Newton with doubling precision */
static void a941_recip(a941_l *y, const a941_l *d, size_t n) {
    a941_l *w = (a941_l *)malloc(n * sizeof(a941_l));
    memset(y, 0, n * sizeof(a941_l));
    a941_setd(y, n, 1.0 / a941_tod(d, n));
    long acc = 45, full = 32L * (long)(n - 1) - 8;
    while (acc < full) {
        size_t k = (size_t)((2 * acc + 64) / 32 + 2);
        if (k > n) k = n;
        size_t o = n - k;
        a941_mul(w, d + o, y + o, k);
        a941_cminus(w, k, 2);
        a941_mul(y + o, y + o, w, k);
        acc *= 2;
        if (acc > 32L * (long)(k - 1) - 8) acc = 32L * (long)(k - 1) - 8;
    }
    free(w);
}

/* z = 1/sqrt(v) */
static void a941_rsqrt(a941_l *z, const a941_l *v, size_t n) {
    a941_l *w = (a941_l *)malloc(n * sizeof(a941_l));
    memset(z, 0, n * sizeof(a941_l));
    a941_setd(z, n, 1.0 / sqrt(a941_tod(v, n)));
    long acc = 45, full = 32L * (long)(n - 1) - 8;
    while (acc < full) {
        size_t k = (size_t)((2 * acc + 64) / 32 + 2);
        if (k > n) k = n;
        size_t o = n - k;
        a941_mul(w, z + o, z + o, k);
        a941_mul(w, w, v + o, k);
        a941_cminus(w, k, 3);
        a941_shr1(w, k);
        a941_mul(z + o, z + o, w, k);
        acc *= 2;
        if (acc > 32L * (long)(k - 1) - 8) acc = 32L * (long)(k - 1) - 8;
    }
    free(w);
}

/* out = arctan(1/m) */
static void a941_atan_inv(a941_l *out, size_t n, uint32_t m) {
    a941_l *u = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *t = (a941_l *)calloc(n, sizeof(a941_l));
    u[n - 1] = 1;
    a941_divs(u, n, m);
    size_t tp = a941_top(u, n);
    memcpy(out, u, n * sizeof(a941_l));
    uint32_t m2 = m * m;
    for (uint32_t k = 1; ; k++) {
        a941_divs(u, tp, m2);
        tp = a941_top(u, tp);
        if (!tp) break;
        memcpy(t, u, tp * sizeof(a941_l));
        a941_divs(t, tp, 2 * k + 1);
        if (k & 1) a941_sub(out, t, tp, n); else a941_add(out, t, tp, n);
    }
    free(u); free(t);
}

static uint32_t a941_get32(const a941_l *t, size_t n, size_t off) {
    size_t w = off / 32;
    unsigned b = (unsigned)(off % 32);
    uint32_t lo = w < n ? t[w] : 0;
    uint32_t hi = w + 1 < n ? t[w + 1] : 0;
    return b ? ((lo >> b) | (hi << (32 - b))) : lo;
}

static uint8_t *a941_dig = NULL;
static size_t a941_have = 0;

static void a941_compute(size_t N) {
    size_t FL = (N * 3322 / 1000 + 160) / 32 + 2;
    size_t n = FL + 1;
    size_t FB = 32 * FL;
    size_t B = n * sizeof(a941_l);
    a941_l *one = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *c5 = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *z = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *x = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *tmp = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *V = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *s = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *num = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *den = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *y = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *t = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *ang = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *q = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *d = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *u = (a941_l *)calloc(n, sizeof(a941_l));
    a941_l *uq = (a941_l *)calloc(n, sizeof(a941_l));
    size_t npmax = FB / 32 + 4;
    a941_l *p = (a941_l *)calloc(npmax, sizeof(a941_l));
    a941_l *p2 = (a941_l *)calloc(2 * npmax, sizeof(a941_l));

    one[n - 1] = 1;
    /* sqrt(5) = 5 / sqrt(5) */
    c5[n - 1] = 5;
    a941_rsqrt(z, c5, n);
    a941_muls(z, n, 5);
    /* x = 3/4 - sqrt5/10 */
    x[n - 2] = 0xC0000000u;
    memcpy(tmp, z, B);
    a941_divs(tmp, n, 10);
    a941_sub(x, tmp, n, n);
    /* V = 1 - x^2, s = sqrt(V) */
    a941_mul(tmp, x, x, n);
    memcpy(V, one, B);
    a941_sub(V, tmp, n, n);
    a941_rsqrt(z, V, n);
    a941_mul(s, V, z, n);
    /* t = (s - x)/(s + x) */
    memcpy(num, s, B); a941_sub(num, x, n, n);
    memcpy(den, s, B); a941_add(den, x, n, n);
    a941_recip(y, den, n);
    a941_mul(t, num, y, n);
    /* ang = pi/4 */
    a941_atan_inv(ang, n, 5);
    a941_muls(ang, n, 4);
    a941_atan_inv(q, n, 239);
    a941_sub(ang, q, n, n);

    /* bit-burst: t < 2^-eprev */
    size_t eprev = 2, e = 4;
    while (3 * eprev < FB) {
        size_t np = (e + 31) / 32;
        for (size_t i = 0; i < np; i++) p[i] = a941_get32(t, n, FB - e + 32 * i);
        np = a941_top(p, np);
        if (np) {
            /* d = 1 + t*r, r = p/2^e */
            a941_mulsh(d, t, n, p, np, e);
            d[n - 1] += 1;
            /* t = t - r : clear bits at positions >= FB - e */
            size_t st = FB - e;
            size_t w = st / 32;
            unsigned b = (unsigned)(st % 32);
            t[w] &= b ? ((1u << b) - 1u) : 0u;
            for (size_t i = w + 1; i < n; i++) t[i] = 0;
            a941_recip(y, d, n);
            a941_mul(t, t, y, n);
            /* ang += arctan(p/2^e) */
            a941_imul(p2, p, np, p, np);
            size_t np2 = a941_top(p2, 2 * np);
            a941_mulsh(u, one, n, p, np, e);
            for (uint32_t k = 0; ; k++) {
                size_t tu = a941_top(u, n);
                if (!tu) break;
                memcpy(uq, u, tu * sizeof(a941_l));
                a941_divs(uq, tu, 2 * k + 1);
                if (k & 1) a941_sub(ang, uq, tu, n); else a941_add(ang, uq, tu, n);
                a941_mulsh(u, u, n, p2, np2, 2 * e);
            }
        }
        eprev = e;
        e *= 2;
    }
    a941_add(ang, t, n, n);

    uint8_t *out = (uint8_t *)malloc(N + 16);
    out[0] = (uint8_t)(ang[n - 1] % 10);
    size_t got = 1;
    memcpy(tmp, ang, B);
    while (got < N) {
        uint64_t c = 0;
        for (size_t i = 0; i < FL; i++) {
            uint64_t v = (uint64_t)tmp[i] * 1000000000u + c;
            tmp[i] = (a941_l)v;
            c = v >> 32;
        }
        uint32_t ch = (uint32_t)c;
        for (size_t k = 0; k < 9; k++) out[got + k] = (uint8_t)((ch / a941_pw9[k]) % 10);
        got += 9;
    }

    free(one); free(c5); free(z); free(x); free(tmp); free(V); free(s);
    free(num); free(den); free(y); free(t); free(ang); free(q); free(d);
    free(u); free(uq); free(p); free(p2);
    free(a941_dig);
    a941_dig = out;
    a941_have = N;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n > a941_have) {
        size_t N = (size_t)n + 32;
        if (a941_have && N < a941_have + a941_have / 2) N = a941_have + a941_have / 2;
        if (N < 64) N = 64;
        a941_compute(N);
    }
    return (seq_t)a941_dig[n - 1];
}
