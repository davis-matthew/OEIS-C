/*
 * A122081  Duplicate of A007140.
 * https://oeis.org/A122081
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = T(n) - T(n-1) - f(n-1,n) + f(n-1,n-1), a(0) = 1, where
 *            f(r,c) = number of r X c binary matrices up to row and column
 *            permutations (A028657), = Sum_{lambda |- r, mu |- c}
 *            2^(Sum_{i,j} gcd(lambda_i,mu_j)) / (z(lambda) z(mu)), T(m) =
 *            number of m X m binary matrices up to row/column permutatio...
 * Range:     i8 n <= 4, i16 n <= 5, i32 n <= 7, i64 n <= 10, i128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 10 (2026-11-21)
 * Helpers:   is_prime_u64, modinv, mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mulmod.h"
#include "../utils/modinv.h"
#include "../utils/is_prime_u64.h"

typedef struct { int nd; int k[32]; int c[32]; } part_t;

typedef struct { part_t *v; size_t n, cap; } plist_t;

static void gen_parts(int rem, int maxp, part_t *cur, plist_t *L)
{
    if (rem == 0) {
        if (L->n == L->cap) {
            L->cap = L->cap ? 2 * L->cap : 64;
            L->v = (part_t *)realloc(L->v, L->cap * sizeof(part_t));
        }
        L->v[L->n++] = *cur;
        return;
    }
    int top = rem < maxp ? rem : maxp;
    for (int k = top; k >= 1; k--) {
        for (int c = 1; c * k <= rem; c++) {
            cur->k[cur->nd] = k;
            cur->c[cur->nd] = c;
            cur->nd++;
            gen_parts(rem - k * c, k - 1, cur, L);
            cur->nd--;
        }
    }
}

static plist_t make_parts(int m)
{
    plist_t L;
    part_t cur;
    L.v = NULL; L.n = 0; L.cap = 0;
    cur.nd = 0;
    gen_parts(m, m, &cur, &L);
    return L;
}

static int gcd_int(int a, int b)
{
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

/* 1/z(lambda) mod p for each partition */
static uint64_t *inv_z(const plist_t *L, uint64_t p)
{
    uint64_t *r = (uint64_t *)malloc((L->n ? L->n : 1) * sizeof(uint64_t));
    for (size_t i = 0; i < L->n; i++) {
        const part_t *q = &L->v[i];
        uint64_t z = 1;
        for (int d = 0; d < q->nd; d++) {
            for (int t = 1; t <= q->c[d]; t++) {
                z = mulmod(z, (uint64_t)q->k[d] % p, p);
                z = mulmod(z, (uint64_t)t % p, p);
            }
        }
        r[i] = modinv(z, p);
    }
    return r;
}

static uint64_t f_mod(const plist_t *A, const uint64_t *ia, const plist_t *B,
                      const uint64_t *ib, const uint64_t *pw2, uint64_t p)
{
    uint64_t s = 0;
    for (size_t i = 0; i < A->n; i++) {
        const part_t *x = &A->v[i];
        for (size_t j = 0; j < B->n; j++) {
            const part_t *y = &B->v[j];
            long e = 0;
            for (int u = 0; u < x->nd; u++)
                for (int w = 0; w < y->nd; w++)
                    e += (long)x->c[u] * y->c[w] * gcd_int(x->k[u], y->k[w]);
            uint64_t t = mulmod(pw2[e], mulmod(ia[i], ib[j], p), p);
            s += t; if (s >= p) s -= p;
        }
    }
    return s;
}

static uint64_t coset_mod(const plist_t *A, const uint64_t *ia,
                          const uint64_t *pw2, uint64_t p)
{
    uint64_t s = 0;
    for (size_t i = 0; i < A->n; i++) {
        const part_t *x = &A->v[i];
        long e = 0;
        for (int u = 0; u < x->nd; u++) {
            long k = x->k[u], c = x->c[u];
            e += c * ((k + 1) / 2) + k * (c * (c - 1) / 2);
            for (int w = u + 1; w < x->nd; w++)
                e += c * (long)x->c[w] * gcd_int(x->k[u], x->k[w]);
        }
        uint64_t t = mulmod(pw2[e], ia[i], p);
        s += t; if (s >= p) s -= p;
    }
    return s;
}

static uint64_t *g_primes = NULL;
static size_t g_np = 0;

static void ensure_primes(size_t K)
{
    if (g_np >= K) return;
    g_primes = (uint64_t *)realloc(g_primes, K * sizeof(uint64_t));
    uint64_t c = g_np ? g_primes[g_np - 1] - 2 : ((uint64_t)1 << 62) - 1;
    while (g_np < K) {
        while (!is_prime_u64(c)) c -= 2;
        g_primes[g_np++] = c;
        c -= 2;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    int m = (int)n;
    size_t K = (size_t)(m * m) / 60 + 2;
    ensure_primes(K);

    plist_t Ln = make_parts(m);
    plist_t Lm = make_parts(m - 1);

    uint64_t *res = (uint64_t *)malloc(K * sizeof(uint64_t));
    uint64_t *pw2 = (uint64_t *)malloc(((size_t)m * m + 2) * sizeof(uint64_t));

    for (size_t q = 0; q < K; q++) {
        uint64_t p = g_primes[q];
        pw2[0] = 1;
        for (int e = 1; e <= m * m + 1; e++) {
            pw2[e] = pw2[e - 1] << 1;
            if (pw2[e] >= p) pw2[e] -= p;
        }
        uint64_t *izn = inv_z(&Ln, p);
        uint64_t *izm = inv_z(&Lm, p);
        uint64_t inv2 = (p + 1) / 2;

        uint64_t fnn = f_mod(&Ln, izn, &Ln, izn, pw2, p);
        uint64_t fmn = f_mod(&Lm, izm, &Ln, izn, pw2, p);
        uint64_t fmm = f_mod(&Lm, izm, &Lm, izm, pw2, p);
        uint64_t cn = coset_mod(&Ln, izn, pw2, p);
        uint64_t cm = coset_mod(&Lm, izm, pw2, p);

        uint64_t Tn = mulmod((fnn + cn) % p, inv2, p);
        uint64_t Tm = mulmod((fmm + cm) % p, inv2, p);

        uint64_t r = Tn;
        r = (r + p - Tm) % p;
        r = (r + p - fmn) % p;
        r = (r + fmm) % p;
        res[q] = r;

        free(izn);
        free(izm);
    }

    /* Garner mixed-radix digits */
    uint64_t *t = (uint64_t *)malloc(K * sizeof(uint64_t));
    for (size_t k = 0; k < K; k++) {
        uint64_t pk = g_primes[k];
        uint64_t v = res[k] % pk;
        for (size_t j = 0; j < k; j++) {
            uint64_t tj = t[j] % pk;
            v = (v + pk - tj) % pk;
            v = mulmod(v, modinv(g_primes[j] % pk, pk), pk);
        }
        t[k] = v;
    }

    seq_t x = 0;
    for (size_t k = K; k-- > 0;) {
        if (x != 0) x = x * (idx_t)g_primes[k];
        x += (idx_t)t[k];
    }

    free(t);
    free(res);
    free(pw2);
    free(Ln.v);
    free(Lm.v);
    return x;
}
