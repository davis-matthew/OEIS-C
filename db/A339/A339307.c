/*
 * A339307  Numbers k such that A228553(k) is prime.
 * https://oeis.org/A339307
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: k is a term iff A228553(k) = Sum_{p+q=2k, p<=q primes}
 *            p*q is prime; A228553(1..K) is computed together by summing p*q
 *            over all prime pairs
 * Range:     u8 n <= 26, u16 n <= 2588, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *g_S = NULL;      /* g_S[k] = A228553(k), 1 <= k <= g_K */
static idx_t g_K = 0;
static idx_t g_scanned = 0;       /* k values already tested */
static idx_t *g_terms = NULL;
static size_t g_cnt = 0, g_cap = 0;

static void g_build(idx_t K)
{
    idx_t lim = 2 * K;
    unsigned char *f = (unsigned char *)calloc((size_t)lim + 1, 1);
    if (!f) abort();
    for (idx_t i = 2; i <= lim; ++i) f[i] = 1;
    for (idx_t p = 2; p * p <= lim; ++p)
        if (f[p])
            for (idx_t q = p * p; q <= lim; q += p) f[q] = 0;
    size_t np = 0;
    for (idx_t i = 3; i <= lim; ++i) if (f[i]) ++np;
    uint64_t *pr = (uint64_t *)malloc((np + 1) * sizeof(uint64_t));
    if (!pr) abort();
    np = 0;
    for (idx_t i = 3; i <= lim; ++i) if (f[i]) pr[np++] = i;
    free(f);

    uint64_t *S = (uint64_t *)calloc((size_t)K + 1, sizeof(uint64_t));
    if (!S) abort();
    if (K >= 2) S[2] += 4;        /* 2 + 2 = 4 */
    for (size_t i = 0; i < np; ++i) {
        uint64_t p = pr[i];
        if (2 * p > lim) break;
        for (size_t j = i; j < np; ++j) {
            uint64_t q = pr[j];
            if (p + q > lim) break;
            S[(p + q) / 2] += p * q;
        }
    }
    free(pr);
    free(g_S);
    g_S = S;
    g_K = K;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (g_cnt < (size_t)n) {
        if (g_scanned >= g_K) {
            idx_t K = g_K ? 2 * g_K : 4096;
            g_build(K);
        }
        idx_t k = ++g_scanned;
        if (is_prime_u64(g_S[k])) {
            if (g_cnt == g_cap) {
                g_cap = g_cap ? g_cap * 2 : 256;
                g_terms = (idx_t *)realloc(g_terms, g_cap * sizeof(idx_t));
                if (!g_terms) abort();
            }
            g_terms[g_cnt++] = k;
        }
    }
    return (seq_t)g_terms[n - 1];
}
