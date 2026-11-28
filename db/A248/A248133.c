/*
 * A248133  Least positive integer m such that m + n divides T(m) + T(n),
 *          where T(.) is given by A002426.
 * https://oeis.org/A248133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m >= 1 such that (m+n) | T(m) + T(n), T = A002426.
 *            Computed by a search over m. M = m+n is factored with a
 *            segmented sieve, and each odd prime p | M is tested using these
 *            facts: Lucas congruence: T(x) == prod T(x_i) (mod p), where x_i
 *            are the base-p digits of x; reflection: T(p-1-k)...
 * Range:     u8 n <= 31, u16 n <= 273, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned __int128 A248133_u128;

#define A248133_B 10000
#define A248133_S 8192

static uint64_t A248133_mm(uint64_t a, uint64_t b, uint64_t M) {
    if (a < 4294967296ULL && b < 4294967296ULL) return (a * b) % M;
    return (uint64_t)(((A248133_u128)a * b) % M);
}

static uint64_t A248133_pw(uint64_t b, uint64_t e, uint64_t M) {
    uint64_t r = 1 % M;
    b %= M;
    while (e) {
        if (e & 1) r = A248133_mm(r, b, M);
        b = A248133_mm(b, b, M);
        e >>= 1;
    }
    return r;
}

static uint64_t A248133_inv(uint64_t a, uint64_t M) {
    __int128 r0 = (__int128)M, r1 = (__int128)(a % M), t0 = 0, t1 = 1;
    while (r1 != 0) {
        __int128 q = r0 / r1, tmp;
        tmp = r0 - q * r1; r0 = r1; r1 = tmp;
        tmp = t0 - q * t1; t0 = t1; t1 = tmp;
    }
    if (t0 < 0) t0 += (__int128)M;
    return (uint64_t)t0;
}

/* ---- tables T(0..p-1) mod p for small primes ---- */
static uint16_t *A248133_tb[A248133_B + 1];

static const uint16_t *A248133_table(uint32_t p) {
    if (!A248133_tb[p]) {
        uint16_t *t = (uint16_t *)malloc(sizeof(uint16_t) * (p + 1));
        uint64_t *iv = (uint64_t *)malloc(sizeof(uint64_t) * (p + 1));
        uint64_t i;
        iv[1] = 1;
        for (i = 2; i < p; i++) iv[i] = (p - (p / i) * iv[p % i] % p) % p;
        t[0] = (uint16_t)(1 % p);
        if (p > 1) t[1] = (uint16_t)(1 % p);
        for (i = 2; i < p; i++) {
            uint64_t v = ((2 * i - 1) % p * t[i - 1] + (3 * (i - 1)) % p * t[i - 2]) % p;
            t[i] = (uint16_t)(v * iv[i] % p);
        }
        free(iv);
        A248133_tb[p] = t;
    }
    return A248133_tb[p];
}

static uint64_t A248133_lucas_tab(uint64_t x, uint32_t p) {
    const uint16_t *t = A248133_table(p);
    uint64_t r = 1 % p;
    while (x) {
        r = r * t[x % p] % p;
        if (!r) return 0;
        x /= p;
    }
    return r;
}

/* ---- exact big T(n), T(n-1) ---- */
static uint32_t *A248133_buf[3];
static uint32_t *A248133_bT, *A248133_bT1;
static size_t A248133_lenT, A248133_lenT1;
static uint64_t A248133_curn = 0;
static uint64_t A248133_rp = 0, A248133_rn, A248133_rn1;

static void A248133_build_big(uint64_t n) {
    size_t cap = (size_t)((n * 51) / 1024 + 6), lp, lc;
    uint32_t *prev, *cur, *nw;
    uint64_t i;
    int k;
    for (k = 0; k < 3; k++) {
        free(A248133_buf[k]);
        A248133_buf[k] = (uint32_t *)calloc(cap, sizeof(uint32_t));
    }
    prev = A248133_buf[0]; cur = A248133_buf[1]; nw = A248133_buf[2];
    prev[0] = 1; cur[0] = 1; lp = 1; lc = 1;
    for (i = 2; i <= n; i++) {
        uint64_t c1 = 2 * i - 1, c2 = 3 * (i - 1), r = 0;
        A248133_u128 carry = 0;
        size_t L = lc + 1, j;
        uint32_t *tmp;
        for (j = 0; j < L; j++) {
            A248133_u128 s = carry + (A248133_u128)c1 * (j < lc ? cur[j] : 0)
                           + (A248133_u128)c2 * (j < lp ? prev[j] : 0);
            nw[j] = (uint32_t)s;
            carry = s >> 32;
        }
        for (j = L; j-- > 0;) {
            uint64_t x = (r << 32) | nw[j];
            nw[j] = (uint32_t)(x / i);
            r = x % i;
        }
        while (L > 1 && nw[L - 1] == 0) L--;
        for (j = L; j < cap; j++) nw[j] = 0;
        tmp = prev; prev = cur; cur = nw; nw = tmp;
        lp = lc; lc = L;
        for (j = 0; j < cap; j++) nw[j] = 0;
    }
    A248133_bT = cur; A248133_lenT = lc;
    A248133_bT1 = prev; A248133_lenT1 = lp;
    A248133_curn = n;
    A248133_rp = 0;
}

static uint64_t A248133_reduce(const uint32_t *x, size_t len, uint64_t p) {
    uint64_t r = 0;
    size_t j;
    if (p < 4294967296ULL) {
        uint64_t mu = UINT64_MAX / p;
        for (j = len; j-- > 0;) {
            uint64_t y = (r << 32) | x[j];
            uint64_t q = (uint64_t)(((A248133_u128)y * mu) >> 64);
            r = y - q * p;
            while (r >= p) r -= p;
        }
    } else {
        for (j = len; j-- > 0;)
            r = (uint64_t)((((A248133_u128)r << 32) | x[j]) % p);
    }
    return r;
}

static void A248133_get_res(uint64_t p) {
    if (A248133_rp != p) {
        A248133_rn = A248133_reduce(A248133_bT, A248133_lenT, p);
        A248133_rn1 = A248133_reduce(A248133_bT1, A248133_lenT1, p);
        A248133_rp = p;
    }
}

/* T(k) mod p directly, k < p, via U_i = i!T_i */
static uint64_t A248133_direct(uint64_t k, uint64_t p) {
    uint64_t U0 = 1, U1 = 1, f = 1, i;
    if (k <= 1) return 1 % p;
    for (i = 2; i <= k; i++) {
        uint64_t c1 = (2 * i - 1) % p;
        uint64_t im = (i - 1) % p;
        uint64_t c2 = A248133_mm(3 % p, A248133_mm(im, im, p), p);
        uint64_t U = (A248133_mm(c1, U1, p) + A248133_mm(c2, U0, p)) % p;
        U0 = U1; U1 = U;
        f = A248133_mm(f, i % p, p);
    }
    return A248133_mm(U1, A248133_inv(f, p), p);
}

/* T(p-1-k) from T(k) mod p, p > 3 */
static uint64_t A248133_reflect(uint64_t tk, uint64_t k, uint64_t p) {
    uint64_t eps = (p % 3 == 1) ? 1 : p - 1;
    uint64_t c = A248133_inv(A248133_pw(p - 3, k, p), p);
    return A248133_mm(A248133_mm(eps, c, p), tk, p);
}

static uint64_t A248133_Tsmall(uint64_t d, uint64_t p, uint64_t n) {
    uint64_t k1 = d, k2 = p - 1 - d, k = k1 < k2 ? k1 : k2, t;
    if (k > (uint64_t)A248133_lenT + 64) {
        if (k1 == n) { A248133_get_res(p); return A248133_rn; }
        if (k1 + 1 == n) { A248133_get_res(p); return A248133_rn1; }
        if (k2 == n) { A248133_get_res(p); return A248133_reflect(A248133_rn, k2, p); }
        if (k2 + 1 == n) { A248133_get_res(p); return A248133_reflect(A248133_rn1, k2, p); }
    }
    t = A248133_direct(k, p);
    return (k == k1) ? t : A248133_reflect(t, k2, p);
}

static uint64_t A248133_lucas_big(uint64_t x, uint64_t p, uint64_t n) {
    uint64_t r = 1 % p;
    while (x) {
        r = A248133_mm(r, A248133_Tsmall(x % p, p, n), p);
        if (!r) return 0;
        x /= p;
    }
    return r;
}

static int A248133_modp_pass(uint64_t m, uint64_t n, uint64_t p) {
    uint64_t tm, tn;
    if (p <= A248133_B) {
        tm = A248133_lucas_tab(m, (uint32_t)p);
        tn = A248133_lucas_tab(n, (uint32_t)p);
    } else {
        tm = A248133_lucas_big(m, p, n);
        if (tm == 0) { tn = A248133_lucas_big(n, p, n); return tn == 0; }
        tn = A248133_lucas_big(n, p, n);
    }
    return (tm + tn) % p == 0;
}

/* T(k) mod q = p^e, exact p-adic sum */
static uint64_t A248133_Tq(uint64_t k, uint64_t p, int e, uint64_t q) {
    uint64_t pv[70];
    uint64_t Sn = 1 % q, Nc = 1 % q, Dc = 1 % q, j;
    long long v = 0;
    int i;
    pv[0] = 1 % q;
    for (i = 1; i < e; i++) pv[i] = pv[i - 1] * p;
    for (j = 0; 2 * j + 2 <= k; j++) {
        uint64_t x1 = k - 2 * j, x2 = k - 2 * j - 1, y = j + 1, y2;
        while (x1 % p == 0) { x1 /= p; v++; }
        while (x2 % p == 0) { x2 /= p; v++; }
        while (y % p == 0) { y /= p; v -= 2; }
        Nc = A248133_mm(Nc, A248133_mm(x1 % q, x2 % q, q), q);
        y2 = A248133_mm(y % q, y % q, q);
        Sn = A248133_mm(Sn, y2, q);
        Dc = A248133_mm(Dc, y2, q);
        if (v < e) Sn = (Sn + A248133_mm(Nc, pv[v], q)) % q;
    }
    return A248133_mm(Sn, A248133_inv(Dc, q), q);
}

/* ---- prime list for sieving ---- */
static uint64_t *A248133_pr = NULL;
static size_t A248133_npr = 0;
static uint64_t A248133_plim = 0;

static void A248133_ensure_primes(uint64_t hi) {
    uint64_t lim, i, j;
    char *s;
    if (A248133_plim && A248133_plim * A248133_plim >= hi) return;
    lim = A248133_plim ? A248133_plim : 1024;
    while (lim * lim < hi) lim *= 2;
    s = (char *)calloc(lim + 1, 1);
    free(A248133_pr);
    A248133_pr = (uint64_t *)malloc(sizeof(uint64_t) * (lim / 2 + 2));
    A248133_npr = 0;
    for (i = 2; i <= lim; i++) {
        if (s[i]) continue;
        A248133_pr[A248133_npr++] = i;
        for (j = i * i; j <= lim; j += i) s[j] = 1;
    }
    free(s);
    A248133_plim = lim;
}

static uint64_t A248133_rem[A248133_S];
static uint64_t A248133_fp[A248133_S][16];
static unsigned char A248133_fe[A248133_S][16];
static unsigned char A248133_fc[A248133_S];

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n, lo;
    if (A248133_curn != N || A248133_bT == NULL) A248133_build_big(N);
    for (lo = N + 1;; lo += A248133_S) {
        uint64_t hi = lo + A248133_S - 1, i;
        size_t k;
        A248133_ensure_primes(hi);
        for (i = 0; i < A248133_S; i++) { A248133_rem[i] = lo + i; A248133_fc[i] = 0; }
        for (k = 0; k < A248133_npr; k++) {
            uint64_t p = A248133_pr[k], x;
            if (p * p > hi) break;
            for (x = ((lo + p - 1) / p) * p; x <= hi; x += p) {
                uint64_t id = x - lo;
                int e = 0;
                while (A248133_rem[id] % p == 0) { A248133_rem[id] /= p; e++; }
                A248133_fp[id][A248133_fc[id]] = p;
                A248133_fe[id][A248133_fc[id]++] = (unsigned char)e;
            }
        }
        for (i = 0; i < A248133_S; i++) {
            if (A248133_rem[i] > 1) {
                A248133_fp[i][A248133_fc[i]] = A248133_rem[i];
                A248133_fe[i][A248133_fc[i]++] = 1;
            }
        }
        for (i = 0; i < A248133_S; i++) {
            uint64_t M = lo + i, m = M - N;
            int ok = 1, j, c = A248133_fc[i];
            for (j = 0; j < c && ok; j++) {
                uint64_t p = A248133_fp[i][j];
                if (p == 2) continue; /* T(k) is always odd */
                if (!A248133_modp_pass(m, N, p)) ok = 0;
            }
            for (j = 0; j < c && ok; j++) {
                int e = A248133_fe[i][j], t;
                uint64_t p = A248133_fp[i][j], q = 1;
                if (e < 2) continue;
                for (t = 0; t < e; t++) q *= p;
                if ((A248133_Tq(m, p, e, q) + A248133_Tq(N, p, e, q)) % q != 0) ok = 0;
            }
            if (ok) return (seq_t)m;
        }
    }
}
