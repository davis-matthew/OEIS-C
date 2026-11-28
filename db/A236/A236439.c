/*
 * A236439  a(n) = |{0 < k < n-2: A000009(m)^2 + A047967(m)^2 is prime with m
 *          = k + phi(n-k)/2}|, where phi(.) is Euler's totient function.
 * https://oeis.org/A236439
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = |{0 < k < n-2: A000009(m)^2 + A047967(m)^2 is prime, m =
 *            k + phi(n-k)/2}|. Computed by search: partition numbers p(m) via
 *            Euler's pentagonal recurrence p(i) = Sum_{k>=1} (-1)^(k+1)
 *            (p(i-k(3k-1)/2) + p(i-k(3k+1)/2)), p(0) = 1, q(i) = A000009(i) =
 *            Sum_k (-1)^k p(i - k(3k-1)) + (-1)^k p(i - k...
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef unsigned __int128 a236439_u128;

static uint64_t *a236439_P = NULL;   /* p(i), W limbs each */
static uint64_t *a236439_Q = NULL;   /* q(i), W limbs each */
static idx_t a236439_cap = 0;
static size_t a236439_W = 0;

static unsigned char *a236439_pc = NULL;  /* 0 unknown, 1 prime, 2 not */
static idx_t a236439_pccap = 0;

static uint32_t *a236439_phi = NULL;
static idx_t a236439_phin = 0;

static uint32_t a236439_sp[400];
static int a236439_nsp = 0;

static idx_t a236439_isqrt(idx_t x)
{
    idx_t r = 0;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static void a236439_add(uint64_t *d, const uint64_t *s, size_t W)
{
    uint64_t c = 0;
    size_t j;
    for (j = 0; j < W; j++) {
        a236439_u128 z = (a236439_u128)d[j] + s[j] + c;
        d[j] = (uint64_t)z;
        c = (uint64_t)(z >> 64);
    }
}

static void a236439_sub(uint64_t *d, const uint64_t *s, size_t W)
{
    uint64_t b = 0;
    size_t j;
    for (j = 0; j < W; j++) {
        uint64_t x = d[j], y = s[j];
        uint64_t r = x - y - b;
        b = (x < y || (x == y && b)) ? 1 : 0;
        d[j] = r;
    }
}

static void a236439_build(idx_t M)
{
    idx_t newcap = M + 1, i, k;
    size_t W;
    uint64_t *P, *Q;
    if (newcap < 2 * a236439_cap) newcap = 2 * a236439_cap;
    if (newcap < 64) newcap = 64;
    W = (size_t)((37 * a236439_isqrt(newcap)) / 640 + 3);
    P = (uint64_t *)calloc((size_t)newcap * W, sizeof(uint64_t));
    Q = (uint64_t *)calloc((size_t)newcap * W, sizeof(uint64_t));
    P[0] = 1;
    Q[0] = 1;
    for (i = 1; i < newcap; i++) {
        uint64_t *dst = P + i * W;
        for (k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2, g2 = g1 + k;
            if (g1 > i) break;
            if (k & 1) {
                a236439_add(dst, P + (i - g1) * W, W);
                if (g2 <= i) a236439_add(dst, P + (i - g2) * W, W);
            } else {
                a236439_sub(dst, P + (i - g1) * W, W);
                if (g2 <= i) a236439_sub(dst, P + (i - g2) * W, W);
            }
        }
    }
    for (i = 1; i < newcap; i++) {
        uint64_t *dst = Q + i * W;
        memcpy(dst, P + i * W, W * sizeof(uint64_t));
        for (k = 1;; k++) {
            idx_t h1 = k * (3 * k - 1), h2 = k * (3 * k + 1);
            if (h1 > i) break;
            if (k & 1) {
                a236439_sub(dst, P + (i - h1) * W, W);
                if (h2 <= i) a236439_sub(dst, P + (i - h2) * W, W);
            } else {
                a236439_add(dst, P + (i - h1) * W, W);
                if (h2 <= i) a236439_add(dst, P + (i - h2) * W, W);
            }
        }
    }
    free(a236439_P);
    free(a236439_Q);
    a236439_P = P;
    a236439_Q = Q;
    a236439_W = W;
    a236439_cap = newcap;
}

static int a236439_ge(const uint64_t *x, const uint64_t *n, size_t L)
{
    size_t j = L;
    while (j-- > 0) {
        if (x[j] != n[j]) return x[j] > n[j];
    }
    return 1;
}

static void a236439_mm(uint64_t *res, const uint64_t *a, const uint64_t *b,
                       const uint64_t *n, size_t L, uint64_t ninv, uint64_t *t)
{
    size_t i, j;
    memset(t, 0, (L + 2) * sizeof(uint64_t));
    for (i = 0; i < L; i++) {
        uint64_t C = 0, m;
        a236439_u128 z;
        for (j = 0; j < L; j++) {
            z = (a236439_u128)a[j] * b[i] + t[j] + C;
            t[j] = (uint64_t)z;
            C = (uint64_t)(z >> 64);
        }
        z = (a236439_u128)t[L] + C;
        t[L] = (uint64_t)z;
        t[L + 1] = (uint64_t)(z >> 64);
        m = t[0] * ninv;
        z = (a236439_u128)m * n[0] + t[0];
        C = (uint64_t)(z >> 64);
        for (j = 1; j < L; j++) {
            z = (a236439_u128)m * n[j] + t[j] + C;
            t[j - 1] = (uint64_t)z;
            C = (uint64_t)(z >> 64);
        }
        z = (a236439_u128)t[L] + C;
        t[L - 1] = (uint64_t)z;
        t[L] = t[L + 1] + (uint64_t)(z >> 64);
    }
    if (t[L] != 0 || a236439_ge(t, n, L)) a236439_sub(t, n, L);
    memcpy(res, t, L * sizeof(uint64_t));
}

static void a236439_init_sp(void)
{
    uint32_t c;
    if (a236439_nsp) return;
    for (c = 2; c < 2000 && a236439_nsp < 400; c++) {
        uint32_t d;
        int ok = 1;
        for (d = 2; d * d <= c; d++)
            if (c % d == 0) { ok = 0; break; }
        if (ok) a236439_sp[a236439_nsp++] = c;
    }
}

static bool a236439_isprime_big(const uint64_t *n, size_t L)
{
    static const uint64_t bases[8] = {2, 3, 5, 7, 11, 13, 17, 19};
    int i, bi;
    uint64_t *R2, *one, *mone, *x, *aM, *t, *tmp;
    uint64_t inv, ninv;
    size_t j, rtz, topbit, bit;
    bool result = true;

    while (L > 0 && n[L - 1] == 0) L--;
    if (L == 0) return false;
    if (L == 1 && n[0] < 2) return false;
    a236439_init_sp();
    for (i = 0; i < a236439_nsp; i++) {
        uint64_t p = a236439_sp[i], r = 0;
        j = L;
        while (j-- > 0) r = (uint64_t)((((a236439_u128)r << 64) | n[j]) % p);
        if (r == 0) return (L == 1 && n[0] == p);
    }
    if (L == 1 && n[0] < (uint64_t)2000 * 2000) return true;

    inv = n[0];
    for (i = 0; i < 5; i++) inv *= 2 - n[0] * inv;
    ninv = (uint64_t)0 - inv;

    tmp = (uint64_t *)calloc(8 * (L + 2), sizeof(uint64_t));
    R2 = tmp; one = R2 + (L + 2); mone = one + (L + 2); x = mone + (L + 2);
    aM = x + (L + 2); t = aM + (L + 2);

    /* R2 = 2^(128L) mod n */
    R2[0] = 1;
    for (j = 0; j < 128 * L; j++) {
        uint64_t c = 0;
        size_t q;
        for (q = 0; q < L; q++) {
            uint64_t nc = R2[q] >> 63;
            R2[q] = (R2[q] << 1) | c;
            c = nc;
        }
        if (c || a236439_ge(R2, n, L)) a236439_sub(R2, n, L);
    }
    /* one = R mod n */
    memset(x, 0, L * sizeof(uint64_t));
    x[0] = 1;
    a236439_mm(one, x, R2, n, L, ninv, t);
    memcpy(mone, n, L * sizeof(uint64_t));
    a236439_sub(mone, one, L);

    /* n-1 = d * 2^rtz, n odd so n-1 = n with bit 0 cleared */
    rtz = 1;
    while (((n[rtz / 64] >> (rtz % 64)) & 1) == 0) rtz++;
    topbit = 64 * L - 1;
    while (((n[topbit / 64] >> (topbit % 64)) & 1) == 0) topbit--;

    for (bi = 0; bi < 8 && result; bi++) {
        size_t s;
        bool pass = false;
        memset(x, 0, L * sizeof(uint64_t));
        x[0] = bases[bi];
        a236439_mm(aM, x, R2, n, L, ninv, t);
        memcpy(x, aM, L * sizeof(uint64_t));
        bit = topbit;
        while (bit-- > rtz) {
            a236439_mm(x, x, x, n, L, ninv, t);
            if ((n[bit / 64] >> (bit % 64)) & 1) a236439_mm(x, x, aM, n, L, ninv, t);
        }
        if (memcmp(x, one, L * sizeof(uint64_t)) == 0 ||
            memcmp(x, mone, L * sizeof(uint64_t)) == 0) pass = true;
        for (s = 1; s < rtz && !pass; s++) {
            a236439_mm(x, x, x, n, L, ninv, t);
            if (memcmp(x, mone, L * sizeof(uint64_t)) == 0) pass = true;
            else if (memcmp(x, one, L * sizeof(uint64_t)) == 0) break;
        }
        if (!pass) result = false;
    }
    free(tmp);
    return result;
}

static bool a236439_test_m(idx_t m)
{
    size_t W = a236439_W, i, j;
    const uint64_t *p = a236439_P + m * W, *q = a236439_Q + m * W;
    uint64_t *d = (uint64_t *)calloc(W, sizeof(uint64_t));
    uint64_t *s = (uint64_t *)calloc(2 * W + 1, sizeof(uint64_t));
    uint64_t *s2 = (uint64_t *)calloc(2 * W + 1, sizeof(uint64_t));
    bool r;
    memcpy(d, p, W * sizeof(uint64_t));
    a236439_sub(d, q, W);
    for (i = 0; i < W; i++) {
        uint64_t c = 0;
        for (j = 0; j < W; j++) {
            a236439_u128 z = (a236439_u128)q[i] * q[j] + s[i + j] + c;
            s[i + j] = (uint64_t)z;
            c = (uint64_t)(z >> 64);
        }
        s[i + W] = c;
    }
    for (i = 0; i < W; i++) {
        uint64_t c = 0;
        for (j = 0; j < W; j++) {
            a236439_u128 z = (a236439_u128)d[i] * d[j] + s2[i + j] + c;
            s2[i + j] = (uint64_t)z;
            c = (uint64_t)(z >> 64);
        }
        s2[i + W] = c;
    }
    a236439_add(s, s2, 2 * W + 1);
    r = a236439_isprime_big(s, 2 * W + 1);
    free(d);
    free(s);
    free(s2);
    return r;
}

static void a236439_build_phi(idx_t n)
{
    idx_t i, j;
    if (n <= a236439_phin) return;
    free(a236439_phi);
    a236439_phi = (uint32_t *)malloc((size_t)(n + 1) * sizeof(uint32_t));
    for (i = 0; i <= n; i++) a236439_phi[i] = (uint32_t)i;
    for (i = 2; i <= n; i++)
        if (a236439_phi[i] == (uint32_t)i)
            for (j = i; j <= n; j += i)
                a236439_phi[j] -= a236439_phi[j] / (uint32_t)i;
    a236439_phin = n;
}

seq_t a(idx_t n)
{
    idx_t k, count = 0, maxm = 0;
    if (n < 4) return 0;
    a236439_build_phi(n);
    for (k = 1; k + 2 < n; k++) {
        idx_t m = k + a236439_phi[n - k] / 2;
        if (m > maxm) maxm = m;
    }
    if (maxm >= a236439_cap) a236439_build(maxm);
    if (maxm >= a236439_pccap) {
        idx_t nc = maxm + 1, i;
        if (nc < 2 * a236439_pccap) nc = 2 * a236439_pccap;
        a236439_pc = (unsigned char *)realloc(a236439_pc, (size_t)nc);
        for (i = a236439_pccap; i < nc; i++) a236439_pc[i] = 0;
        a236439_pccap = nc;
    }
    for (k = 1; k + 2 < n; k++) {
        idx_t m = k + a236439_phi[n - k] / 2;
        if (a236439_pc[m] == 0) a236439_pc[m] = a236439_test_m(m) ? 1 : 2;
        if (a236439_pc[m] == 1) count++;
    }
    return (seq_t)count;
}
