/*
 * A101618  Indices of semiprimes in A001003.
 * https://oeis.org/A101618
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more, less
 * Formula:   search: a(n) = n-th k with A001003(k) in A001358 (semiprimes).
 *            A001003 via (k+1)*a(k) = (6k-3)*a(k-1) - (k-2)*a(k-2), a(0) =
 *            a(1) = 1, computed in a private multiprecision type;
 *            semiprimality by trial division to 2^20, Miller-Rabin and
 *            Pollard-Brent rho
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

#define A101618_BL 520

typedef struct { int n; uint32_t d[A101618_BL]; } big_t;

static void big_norm(big_t *a) { while (a->n > 0 && a->d[a->n - 1] == 0) a->n--; }
static void big_set(big_t *a, uint64_t v) { a->n = 0; while (v) { a->d[a->n++] = (uint32_t)v; v >>= 32; } }
static int big_is_one(const big_t *a) { return a->n == 1 && a->d[0] == 1; }
static uint64_t big_low64(const big_t *a) {
    uint64_t v = 0;
    if (a->n > 0) v = a->d[0];
    if (a->n > 1) v |= (uint64_t)a->d[1] << 32;
    return v;
}
static int big_cmp(const big_t *a, const big_t *b) {
    int i;
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (i = a->n - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
static void big_sub(big_t *a, const big_t *b) { /* a >= b */
    uint32_t br = 0; int i;
    for (i = 0; i < a->n; i++) {
        uint64_t bi = (i < b->n) ? b->d[i] : 0;
        uint64_t s = (uint64_t)a->d[i] - bi - br;
        a->d[i] = (uint32_t)s;
        br = (uint32_t)(s >> 63);
    }
    big_norm(a);
}
static void big_mul_small(big_t *a, uint32_t k) {
    uint64_t c = 0; int i;
    for (i = 0; i < a->n; i++) {
        uint64_t s = (uint64_t)a->d[i] * k + c;
        a->d[i] = (uint32_t)s; c = s >> 32;
    }
    if (c) a->d[a->n++] = (uint32_t)c;
    big_norm(a);
}
static uint32_t big_divmod_small(big_t *a, uint32_t k) {
    uint64_t r = 0; int i;
    for (i = a->n - 1; i >= 0; i--) {
        r = (r << 32) | a->d[i];
        a->d[i] = (uint32_t)(r / k);
        r %= k;
    }
    big_norm(a);
    return (uint32_t)r;
}
static uint32_t big_mod_small(const big_t *a, uint32_t k) {
    uint64_t r = 0; int i;
    for (i = a->n - 1; i >= 0; i--) r = ((r << 32) | a->d[i]) % k;
    return (uint32_t)r;
}
static void big_shl1(big_t *a) {
    uint32_t c = 0; int i;
    for (i = 0; i < a->n; i++) {
        uint32_t nc = a->d[i] >> 31;
        a->d[i] = (a->d[i] << 1) | c; c = nc;
    }
    if (c) a->d[a->n++] = c;
}
static void big_shr1(big_t *a) {
    int i;
    for (i = 0; i < a->n; i++) {
        a->d[i] >>= 1;
        if (i + 1 < a->n) a->d[i] |= a->d[i + 1] << 31;
    }
    big_norm(a);
}
static void big_div(const big_t *a, const big_t *b, big_t *q) {
    big_t r; long i; int j;
    r.n = 0;
    q->n = a->n;
    for (j = 0; j < a->n; j++) q->d[j] = 0;
    for (i = (long)a->n * 32 - 1; i >= 0; i--) {
        big_shl1(&r);
        if ((a->d[i >> 5] >> (i & 31)) & 1) {
            if (r.n == 0) { r.n = 1; r.d[0] = 0; }
            r.d[0] |= 1;
        }
        if (big_cmp(&r, b) >= 0) { big_sub(&r, b); q->d[i >> 5] |= 1u << (i & 31); }
    }
    big_norm(q);
}
static void big_gcd_odd(big_t a, const big_t *M, big_t *g) {
    big_t b = *M;
    big_norm(&a);
    while (a.n) {
        while (!(a.d[0] & 1)) big_shr1(&a);
        if (big_cmp(&a, &b) < 0) { big_t t = a; a = b; b = t; }
        big_sub(&a, &b);
    }
    *g = b;
}

/* ---- Montgomery arithmetic on raw limb arrays ---- */
typedef struct {
    int n; uint32_t minv;
    uint32_t m[A101618_BL], r2[A101618_BL], one[A101618_BL];
} mont_t;

static int arr_ge(const uint32_t *a, const uint32_t *b, int n) {
    int i;
    for (i = n - 1; i >= 0; i--) if (a[i] != b[i]) return a[i] > b[i];
    return 1;
}
static void arr_sub(uint32_t *a, const uint32_t *b, int n) {
    uint32_t br = 0; int i;
    for (i = 0; i < n; i++) {
        uint64_t s = (uint64_t)a[i] - b[i] - br;
        a[i] = (uint32_t)s; br = (uint32_t)(s >> 63);
    }
}
static void montmul(const mont_t *C, const uint32_t *a, const uint32_t *b, uint32_t *r) {
    int n = C->n, i, j;
    const uint32_t *m = C->m;
    uint32_t t[A101618_BL + 2];
    for (j = 0; j < n + 2; j++) t[j] = 0;
    for (i = 0; i < n; i++) {
        uint64_t c = 0, s; uint32_t bi = b[i], u;
        for (j = 0; j < n; j++) { s = (uint64_t)a[j] * bi + t[j] + c; t[j] = (uint32_t)s; c = s >> 32; }
        s = (uint64_t)t[n] + c; t[n] = (uint32_t)s; t[n + 1] = (uint32_t)(s >> 32);
        u = t[0] * C->minv;
        s = (uint64_t)u * m[0] + t[0]; c = s >> 32;
        for (j = 1; j < n; j++) { s = (uint64_t)u * m[j] + t[j] + c; t[j - 1] = (uint32_t)s; c = s >> 32; }
        s = (uint64_t)t[n] + c; t[n - 1] = (uint32_t)s; c = s >> 32;
        t[n] = t[n + 1] + (uint32_t)c;
    }
    if (t[n] || arr_ge(t, m, n)) arr_sub(t, m, n);
    memcpy(r, t, sizeof(uint32_t) * (size_t)n);
}
static void mont_init(mont_t *C, const big_t *M) {
    int n = M->n, i, k;
    uint32_t x, m0, tmp[A101618_BL];
    C->n = n;
    for (i = 0; i < n; i++) C->m[i] = M->d[i];
    m0 = C->m[0]; x = m0;
    for (k = 0; k < 5; k++) x *= 2u - m0 * x;
    C->minv = (uint32_t)0 - x;
    for (i = 0; i < n; i++) C->r2[i] = 0;
    C->r2[0] = 1;
    for (k = 0; k < 64 * n; k++) {
        uint32_t c = 0;
        for (i = 0; i < n; i++) { uint32_t nc = C->r2[i] >> 31; C->r2[i] = (C->r2[i] << 1) | c; c = nc; }
        if (c || arr_ge(C->r2, C->m, n)) arr_sub(C->r2, C->m, n);
    }
    for (i = 0; i < n; i++) tmp[i] = 0;
    tmp[0] = 1;
    montmul(C, tmp, C->r2, C->one);
}

static int mr_big(const big_t *M) { /* M odd, > 2^64 */
    static const uint32_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    static mont_t C;
    uint32_t a[A101618_BL], aM[A101618_BL], x[A101618_BL], mone[A101618_BL];
    big_t d, one;
    int s = 0, n, bi, i;
    mont_init(&C, M);
    n = C.n;
    d = *M; big_set(&one, 1); big_sub(&d, &one);
    while (!(d.d[0] & 1)) { big_shr1(&d); s++; }
    memcpy(mone, C.m, sizeof(uint32_t) * (size_t)n);
    arr_sub(mone, C.one, n);
    for (bi = 0; bi < 12; bi++) {
        long b; int started = 0, ok = 0, r;
        for (i = 0; i < n; i++) a[i] = 0;
        a[0] = bases[bi];
        montmul(&C, a, C.r2, aM);
        memcpy(x, C.one, sizeof(uint32_t) * (size_t)n);
        for (b = (long)d.n * 32 - 1; b >= 0; b--) {
            int bit = (d.d[b >> 5] >> (b & 31)) & 1;
            if (started) montmul(&C, x, x, x);
            if (bit) { montmul(&C, x, aM, x); started = 1; }
        }
        if (!memcmp(x, C.one, sizeof(uint32_t) * (size_t)n) ||
            !memcmp(x, mone, sizeof(uint32_t) * (size_t)n)) continue;
        for (r = 1; r < s; r++) {
            montmul(&C, x, x, x);
            if (!memcmp(x, mone, sizeof(uint32_t) * (size_t)n)) { ok = 1; break; }
        }
        if (!ok) return 0;
    }
    return 1;
}

static int isprime_big(const big_t *m) {
    if (m->n <= 2) return is_prime_u64(big_low64(m)) ? 1 : 0;
    if (!(m->d[0] & 1)) return 0;
    return mr_big(m);
}

static void rho_step(const mont_t *C, uint32_t *y, const uint32_t *cc) {
    int n = C->n, i;
    uint64_t c = 0;
    montmul(C, y, y, y);
    for (i = 0; i < n; i++) {
        uint64_t s = (uint64_t)y[i] + cc[i] + c;
        y[i] = (uint32_t)s; c = s >> 32;
    }
    if (c || arr_ge(y, C->m, n)) arr_sub(y, C->m, n);
}
static void arr_absdiff(const uint32_t *x, const uint32_t *y, uint32_t *d, int n) {
    if (arr_ge(x, y, n)) { memcpy(d, x, sizeof(uint32_t) * (size_t)n); arr_sub(d, y, n); }
    else { memcpy(d, y, sizeof(uint32_t) * (size_t)n); arr_sub(d, x, n); }
}
static void arr_gcd(const uint32_t *v, int n, const big_t *M, big_t *g) {
    big_t a; int i;
    a.n = n;
    for (i = 0; i < n; i++) a.d[i] = v[i];
    big_norm(&a);
    big_gcd_odd(a, M, g);
}

static int rho_big(const big_t *M, big_t *F, long budget) { /* M odd composite */
    static mont_t C;
    uint32_t x[A101618_BL], y[A101618_BL], ys[A101618_BL], q[A101618_BL],
             cc[A101618_BL], df[A101618_BL];
    unsigned cst;
    int n, i;
    big_t g;
    mont_init(&C, M);
    n = C.n;
    for (cst = 1; cst <= 3 && budget > 0; cst++) {
        long r = 1;
        int done = 0;
        for (i = 0; i < n; i++) { y[i] = 0; cc[i] = 0; }
        y[0] = 2; cc[0] = cst;
        memcpy(q, C.one, sizeof(uint32_t) * (size_t)n);
        big_set(&g, 1);
        while (!done && budget > 0) {
            long k = 0, j;
            memcpy(x, y, sizeof(uint32_t) * (size_t)n);
            for (j = 0; j < r; j++) rho_step(&C, y, cc);
            budget -= r;
            while (k < r) {
                long lim = r - k < 128 ? r - k : 128;
                memcpy(ys, y, sizeof(uint32_t) * (size_t)n);
                for (j = 0; j < lim; j++) {
                    rho_step(&C, y, cc);
                    arr_absdiff(x, y, df, n);
                    montmul(&C, q, df, q);
                }
                budget -= lim;
                arr_gcd(q, n, M, &g);
                k += lim;
                if (!big_is_one(&g)) break;
            }
            if (!big_is_one(&g)) done = 1;
            else r *= 2;
        }
        if (!done) break;
        if (big_cmp(&g, M) == 0) {
            int t = 0;
            do {
                rho_step(&C, ys, cc);
                arr_absdiff(x, ys, df, n);
                arr_gcd(df, n, M, &g);
                t++;
            } while (big_is_one(&g) && t < 130);
            if (big_cmp(&g, M) == 0 || big_is_one(&g)) continue;
        }
        *F = g;
        return 1;
    }
    return 0;
}

static uint32_t *A101618_P = NULL;
static size_t A101618_NP = 0;
static void A101618_sieve(void) {
    uint32_t L = 1u << 20, i;
    unsigned char *c;
    if (A101618_P) return;
    c = (unsigned char *)calloc((size_t)L + 1, 1);
    A101618_P = (uint32_t *)malloc(sizeof(uint32_t) * 90000);
    for (i = 2; i <= L; i++) {
        if (!c[i]) {
            uint64_t j;
            A101618_P[A101618_NP++] = i;
            for (j = (uint64_t)i * i; j <= L; j += i) c[j] = 1;
        }
    }
    free(c);
}

static int is_semiprime_big(const big_t *N) {
    big_t m = *N, f, g;
    int cnt = 0;
    size_t k;
    if (N->n == 0 || big_is_one(N)) return 0;
    A101618_sieve();
    for (k = 0; k < A101618_NP; k++) {
        uint32_t p = A101618_P[k];
        if (m.n <= 2) {
            uint64_t v = big_low64(&m);
            if ((uint64_t)p * p > v) return (v == 1) ? (cnt == 2) : (cnt == 1);
        }
        if (big_mod_small(&m, p) == 0) {
            do { big_divmod_small(&m, p); cnt++; } while (cnt < 3 && big_mod_small(&m, p) == 0);
            if (cnt >= 2) return cnt == 2 && big_is_one(&m);
            if (big_is_one(&m)) return 0;
            return isprime_big(&m);
        }
    }
    /* no prime factor below 2^20 */
    if (isprime_big(&m)) return 0;
    if (m.n <= 2 && big_low64(&m) < ((uint64_t)1 << 60)) return 1;
    if (rho_big(&m, &f, 60000)) {
        big_div(&m, &f, &g);
        return isprime_big(&f) && isprime_big(&g);
    }
    return 0;
}

static big_t A101618_X1, A101618_X2, A101618_T1, A101618_T2;
static idx_t A101618_cur = 0;
static idx_t A101618_terms[256];
static int A101618_nt = 0;
static int A101618_dead = 0;

seq_t a(idx_t n) {
    if (!A101618_cur) {
        big_set(&A101618_X2, 1);
        big_set(&A101618_X1, 1);
        A101618_cur = 1;
    }
    while ((idx_t)A101618_nt < n && !A101618_dead) {
        idx_t i = A101618_cur + 1;
        if (A101618_X1.n >= A101618_BL - 4 || A101618_nt >= 256) { A101618_dead = 1; break; }
        A101618_T1 = A101618_X1;
        A101618_T2 = A101618_X2;
        big_mul_small(&A101618_T1, (uint32_t)(6 * i - 3));
        big_mul_small(&A101618_T2, (uint32_t)(i - 2));
        big_sub(&A101618_T1, &A101618_T2);
        big_divmod_small(&A101618_T1, (uint32_t)(i + 1));
        A101618_X2 = A101618_X1;
        A101618_X1 = A101618_T1;
        A101618_cur = i;
        if (is_semiprime_big(&A101618_X1)) A101618_terms[A101618_nt++] = i;
    }
    if (n < 1 || n > (idx_t)A101618_nt) return 0;
    return (seq_t)A101618_terms[n - 1];
}
