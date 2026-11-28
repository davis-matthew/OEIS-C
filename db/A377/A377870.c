/*
 * A377870  a(n) = A359550(n) * A359550(A276085(n)), where A359550 is
 *          multiplicative with a(p^e) = 1 if p > e, otherwise 0, and A276085
 *          is fully additive with a(p) = p#/p.
 * https://oeis.org/A377870
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A359550(n) * A377868(n); A359550(n) = 1 iff p > e for every
 *            p^e || n; A377868(n) = 1 iff v_p(m) < p for every prime p, m = A276085(n),
 *            decided exactly as in A377868 (p^p | m needs p ln p <= ln m, tested by
 *            residues mod p^p / p^2 from prefix products of the primes), a(1) = 0
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   bignum, factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"
#include "../utils/factor_u64.h"

typedef unsigned __int128 A377868_u;

static uint32_t *A377868_pr = NULL;     /* primes in increasing order */
static int A377868_np = 0;
static uint64_t A377868_lim = 0;
/* small primes p <= 23: prefix products of all primes mod p^p */
static A377868_u *A377868_S[9];
static A377868_u A377868_SM[9];
/* primes p >= 29: row r holds prefix products, skipping p itself, mod p^2 */
static uint32_t **A377868_T = NULL;
static int *A377868_Tlen = NULL;
static int A377868_Tcap = 0;

static A377868_u A377868_mulmod(A377868_u x, A377868_u y, A377868_u m)
{
    if (m >> 64 == 0) return (x % m) * (y % m) % m;
    A377868_u r = 0;
    x %= m; y %= m;
    while (y) { if (y & 1) { r += x; if (r >= m || r < x) r -= m; } y >>= 1; A377868_u t = x; x += x; if (x >= m || x < t) x -= m; }
    return r;
}

static void A377868_grow(uint64_t need)
{
    if (need <= A377868_lim) return;
    uint64_t L = A377868_lim ? A377868_lim : 4096;
    while (L < need) L *= 2;
    unsigned char *s = (unsigned char *)calloc(L + 1, 1);
    free(A377868_pr);
    A377868_pr = (uint32_t *)malloc(sizeof(uint32_t) * (L / 2 + 16));
    A377868_np = 0;
    for (uint64_t i = 2; i <= L; i++) if (!s[i]) { A377868_pr[A377868_np++] = (uint32_t)i; for (uint64_t j = i * i; j <= L; j += i) s[j] = 1; }
    free(s);
    A377868_lim = L;
    for (int k = 0; k < 9; k++) {
        uint32_t p = A377868_pr[k];
        A377868_u M = 1;
        for (uint32_t i = 0; i < p; i++) M *= p;
        A377868_SM[k] = M;
        free(A377868_S[k]);
        A377868_S[k] = (A377868_u *)malloc(sizeof(A377868_u) * (A377868_np + 1));
        A377868_S[k][0] = 1 % M;
        for (int j = 0; j < A377868_np; j++) A377868_S[k][j + 1] = A377868_mulmod(A377868_S[k][j], A377868_pr[j], M);
    }
    for (int r = 0; r < A377868_Tcap; r++) A377868_Tlen[r] = -1;   /* rebuild rows on demand */
}

/* row for the prime p = A377868_pr[9 + r]: T[j] = Prod_{i<j, pr[i] != p} pr[i] mod p^2 */
static const uint32_t *A377868_row(int r)
{
    if (r >= A377868_Tcap) {
        int nc = A377868_Tcap ? A377868_Tcap : 256;
        while (nc <= r) nc *= 2;
        A377868_T = (uint32_t **)realloc(A377868_T, sizeof(uint32_t *) * nc);
        A377868_Tlen = (int *)realloc(A377868_Tlen, sizeof(int) * nc);
        for (int i = A377868_Tcap; i < nc; i++) { A377868_T[i] = NULL; A377868_Tlen[i] = -1; }
        A377868_Tcap = nc;
    }
    if (A377868_Tlen[r] != A377868_np) {
        uint64_t p = A377868_pr[9 + r], M = p * p;
        uint32_t *t = (uint32_t *)realloc(A377868_T[r], sizeof(uint32_t) * (A377868_np + 1));
        t[0] = 1;
        for (int j = 0; j < A377868_np; j++) t[j + 1] = (A377868_pr[j] == p) ? t[j] : (uint32_t)((uint64_t)t[j] * A377868_pr[j] % M);
        A377868_T[r] = t;
        A377868_Tlen[r] = A377868_np;
    }
    return A377868_T[r];
}

/* exact v_p(m) >= p ?  (m = Sum e_i A(q_i)), by residues mod p^k */
static int A377868_deep(uint64_t p, const int *qi, const unsigned *qe, int c)
{
    A377868_u M = (A377868_u)p * p;
    for (unsigned k = 3; k <= p; k++) {
        if (M > ((A377868_u)1 << 120) / p) {
            /* p^k beyond 120 bits: form m exactly and divide by p */
            bn x = {0}, t = {0};
            bn_set_u64(&x, 0);
            for (int i = 0; i < c; i++) {
                bn_set_u64(&t, qe[i]);
                for (int j = 0; j < qi[i]; j++) bn_mul_u32(&t, A377868_pr[j]);
                bn_add(&x, &x, &t);
            }
            unsigned v = 0;
            while (v < p && bn_mod_u32(&x, (uint32_t)p) == 0) { bn_divmod_u32(&x, (uint32_t)p); v++; }
            bn_free(&x); bn_free(&t);
            return v >= p;
        }
        M *= p;
        A377868_u s = 0;
        for (int i = 0; i < c; i++) {
            A377868_u t = qe[i] % M;
            for (int j = 0; j < qi[i]; j++) t = A377868_mulmod(t, A377868_pr[j], M);
            s = (s + t) % M;
        }
        if (s != 0) return 0;
    }
    return 1;
}

static seq_t A377868_a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 1) return 0;
    uint64_t qp[16]; unsigned qe[16]; int c = 0;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        qp[c] = p; qe[c] = e; c++;
    }
    uint64_t qmax = qp[c - 1];
    A377868_grow(qmax + 1);
    int qi[16];                                         /* index of q_i among the primes */
    for (int i = 0, j = 0; i < c; i++) { while (A377868_pr[j] != qp[i]) j++; qi[i] = j; }
    double lnm = 1.0163 * (double)qmax + log(64.0) + 1.0;
    /* p <= 23: m mod p^p directly */
    for (int k = 0; k < 9; k++) {
        double p = A377868_pr[k];
        if (p * log(p) > lnm) break;
        A377868_u M = A377868_SM[k], s = 0;
        for (int i = 0; i < c; i++) s = (s + A377868_mulmod(qe[i], A377868_S[k][qi[i]], M)) % M;
        if (s == 0) return 0;
    }
    /* p >= 29: m mod p^2 from the tables */
    for (int r = 0; 9 + r < A377868_np; r++) {
        uint64_t p = A377868_pr[9 + r];
        if ((double)p * log((double)p) > lnm) break;
        const uint32_t *t = A377868_row(r);
        uint64_t M = p * p, s = 0;
        for (int i = 0; i < c; i++) {
            uint64_t v = t[qi[i]];
            if (qp[i] > p) v = v * p % M;               /* A(q) contains p once */
            s = (s + (uint64_t)qe[i] % M * v) % M;
        }
        if (s == 0 && A377868_deep(p, qi, qe, c)) return 0;
    }
    return 1;
}

/* A359550(n): 1 iff p > e for every p^e || n */
static int A377870_ok(uint64_t n)
{
    uint64_t primes[64], exps[64];
    size_t cnt = 0;
    if (n <= 1) return 1;
    factor_u64(n, primes, exps, &cnt);
    for (size_t i = 0; i < cnt; ++i) if (primes[i] <= exps[i]) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    if (!A377870_ok((uint64_t)n)) return (seq_t)0;
    return A377868_a(n);
}
