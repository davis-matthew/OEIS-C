/*
 * A122483  Numbers m such that A049060(m)*sigma(m) = k*uphi(m)*m for some
 *          integer k.
 * https://oeis.org/A122483
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th m>1 such that A049060(m)*sigma(m) is divisible by
 *            uphi(m)*m, where uphi(m) = Prod_{p^e||m} (p^e-1) is the unitary
 *            totient; found by a DFS over prime factorizations, with the
 *            largest prime (exponent 1) found by factoring
 *            A049060(s)*sigma(s) for the cofactor s
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 12, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 oeis_u128;

static uint64_t *g_primes = 0;
static size_t g_np = 0;
static uint64_t g_L = 0;
static uint64_t *g_terms = 0;
static size_t g_nt = 0, g_cap = 0;
static uint64_t g_done_L = 0;
static size_t g_done_n = 0;

static void push_term(uint64_t m)
{
    if (g_nt == g_cap) {
        g_cap = g_cap ? g_cap * 2 : 64;
        g_terms = (uint64_t *)realloc(g_terms, g_cap * sizeof(uint64_t));
    }
    g_terms[g_nt++] = m;
}

static void build_pr(uint64_t lim)
{
    char *comp = (char *)calloc((size_t)lim + 1, 1);
    size_t cnt = 0;
    uint64_t i, j;
    free(g_primes);
    g_primes = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)lim / 2 + 10));
    for (i = 2; i <= lim; i++) {
        if (!comp[i]) {
            g_primes[cnt++] = i;
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    g_np = cnt;
    free(comp);
}

static void dfs(uint64_t s, oeis_u128 A, oeis_u128 sg, oeis_u128 uph, size_t idx)
{
    uint64_t L = g_L;
    size_t i;
    if (s > 1) {
        /* last prime with exponent 1 */
        oeis_u128 T = A * sg;
        uint64_t lim = L / s;
        uint64_t maxp = g_primes[idx - 1];
        oeis_u128 R = T;
        size_t k;
        bool exhausted = true;
        for (k = 0; k < g_np; k++) {
            uint64_t p = g_primes[k];
            if (p > lim) { exhausted = false; R = 1; break; }
            if ((oeis_u128)p * p > R) { exhausted = false; break; }
            if (R % p == 0) {
                if (p > maxp) {
                    oeis_u128 num = T * (p + 1);
                    oeis_u128 den = uph * (oeis_u128)s * p;
                    if (num % den == 0) push_term(s * p);
                }
                while (R % p == 0) R /= p;
            }
        }
        if (!exhausted && R > 1 && R <= lim && R > maxp) {
            uint64_t P = (uint64_t)R;
            oeis_u128 num = T * (P + 1);
            oeis_u128 den = uph * (oeis_u128)s * P;
            if (num % den == 0) push_term(s * P);
        }
    }
    for (i = idx; i < g_np; i++) {
        uint64_t p = g_primes[i];
        uint64_t pe, v;
        int e;
        if ((oeis_u128)s * p * p > L) break;
        pe = p;
        for (e = 1;; e++) {
            oeis_u128 sgc, Ac, uc;
            v = s * pe;
            if (v > L) break;
            if (e >= 2 || (oeis_u128)v * (p + 1) <= L) {
                sgc = ((oeis_u128)pe * p - 1) / (p - 1);
                Ac = sgc - 2;
                uc = (oeis_u128)pe - 1;
                if (e >= 2) {
                    oeis_u128 TA = A * Ac * sg * sgc;
                    if (TA % (uph * uc * (oeis_u128)v / 1 / 1 * 1) == 0 && 0) {}
                    {
                        oeis_u128 den = uph * uc * (oeis_u128)v;
                        if (TA % den == 0) push_term(v);
                    }
                }
                if ((oeis_u128)v * (p + 1) <= L)
                    dfs(v, A * Ac, sg * sgc, uph * uc, i + 1);
            }
            if ((oeis_u128)pe * p > L) break;
            pe *= p;
        }
    }
}

static int cmp_u64(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static void run(uint64_t L)
{
    uint64_t r = 1, lim;
    while (r * r < L) r++;
    lim = 4 * r + 200;
    build_pr(lim);
    g_L = L;
    g_nt = 0;
    dfs(1, 1, 1, 1, 0);
    qsort(g_terms, g_nt, sizeof(uint64_t), cmp_u64);
    g_done_L = L;
    g_done_n = g_nt;
}

seq_t a(idx_t n)
{
    uint64_t L = g_done_L ? g_done_L : 20000;
    while (g_done_L == 0 || g_done_n < (size_t)n) {
        if (g_done_L != 0) L = g_done_L * 4;
        if (L > 4000000000000000ULL) break;
        run(L);
    }
    if ((size_t)n > g_done_n) return (seq_t)0;
    return (seq_t)g_terms[n - 1];
}
