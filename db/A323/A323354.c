/*
 * A323354  Odd n such that A015525(n) is not squarefree.
 * https://oeis.org/A323354
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd m such that A015525(m) is not squarefree, where
 *            A015525(m) = 3*A015525(m-1) + 8*A015525(m-2), A015525(0)=0,
 *            A015525(1)=1. Computed by a sieve over primes p: p^2 |
 *            A015525(m) iff rank_of_apparition(p^2) divides m
 * Range:     u8 n <= 28, u16 n <= 5487, u32 n <= 5487, u64 n <= 5487,
 *            u128 n <= 5487, big any n
 * Validated: full, pass, 5487 terms through n = 5487 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static idx_t *A323354_terms = 0;
static idx_t A323354_cnt = 0;
static idx_t A323354_lim = 0;

static void A323354_build(idx_t N)
{
    unsigned char *isc = (unsigned char *)calloc((size_t)N + 1, 1);   /* composite flags */
    unsigned char *mark = (unsigned char *)calloc((size_t)N + 1, 1);
    idx_t p, k;
    for (p = 2; p <= N; ++p) {
        if (isc[p]) continue;
        for (k = p * p; k <= N; k += p) isc[k] = 1;
        {
            uint64_t p2 = (uint64_t)p * p;
            uint64_t prev = 0, cur = 1;   /* u0, u1 mod p^2 */
            idx_t lim = N / p;
            idx_t z = 0;
            idx_t i;
            if (lim < 1) continue;
            for (i = 1; i <= lim; ++i) {
                if (cur % p == 0) { z = i; break; }
                uint64_t nx = (3 * cur + 8 * prev) % p2;
                prev = cur;
                cur = nx;
            }
            if (!z) continue;
            idx_t r = (cur == 0) ? z : z * p;
            if (r > N || (r & 1) == 0) continue;
            for (k = r; k <= N; k += 2 * r) mark[k] = 1;
        }
    }
    {
        idx_t c = 0;
        for (k = 1; k <= N; ++k) if (mark[k]) ++c;
        free(A323354_terms);
        A323354_terms = (idx_t *)malloc(sizeof(idx_t) * ((size_t)c + 1));
        c = 0;
        for (k = 1; k <= N; ++k) if (mark[k]) A323354_terms[c++] = k;
        A323354_cnt = c;
        A323354_lim = N;
    }
    free(isc);
    free(mark);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A323354_lim == 0) A323354_build(4096);
    while (A323354_cnt < n) A323354_build(A323354_lim * 2);
    return (seq_t)A323354_terms[n - 1];
}
