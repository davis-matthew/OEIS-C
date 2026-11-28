/*
 * A369976  Numbers k for which A369974(k) is odd.
 * https://oeis.org/A369976
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve. Let S = A369002 and g = A369974, the Dirichlet inverse of
 *            the characteristic function of S: g(1) = 1, g(n) = -Sum_{d|n,
 *            d<n, n/d in S} g(d). Only parity matters, so mod 2: g(n) =
 *            Sum_{d|n, d<n, n/d in S} g(d). a(n) lists the k with g(k) odd
 * Range:     u8 n <= 77, u16 n <= 21017, u32 n <= 21017, u64 n <= 21017,
 *            u128 n <= 21017, big any n
 * Validated: full, pass, 21017 terms through n = 21017 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* k in A369002  <=>  v2(k') > v2(k) */
static bool A369976_inS(uint64_t k)
{
    int e2 = 0;
    uint64_t t = k;
    while ((t & 1ULL) == 0) { ++e2; t >>= 1; }
    uint64_t mask = (((uint64_t)1) << (e2 + 1)) - 1;
    uint64_t d = 0;
    if (e2 > 0) d += (k / 2) * (uint64_t)e2;
    for (uint64_t p = 3; p * p <= t; p += 2) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { ++e; t /= p; }
            d += (k / p) * e;
        }
    }
    if (t > 1) d += k / t;
    return (d & mask) == 0;
}

static uint64_t *A369976_terms = NULL;
static size_t A369976_cnt = 0;

static void A369976_build(uint64_t L)
{
    uint64_t *slist = (uint64_t *)malloc(((size_t)L + 1) * sizeof(uint64_t));
    unsigned char *g = (unsigned char *)calloc((size_t)L + 1, 1);
    uint64_t *nt = (uint64_t *)malloc(((size_t)L + 1) * sizeof(uint64_t));
    if (!slist || !g || !nt) exit(1);
    size_t ns = 0;
    for (uint64_t k = 2; k <= L; k++)
        if (A369976_inS(k)) slist[ns++] = k;
    g[1] = 1;
    size_t c = 0;
    for (uint64_t d = 1; d <= L; d++) {
        if (!g[d]) continue;
        nt[c++] = d;
        for (size_t i = 0; i < ns; i++) {
            uint64_t m = slist[i];
            if (m > L / d) break;
            g[d * m] ^= 1;
        }
    }
    free(slist);
    free(g);
    if (A369976_terms) free(A369976_terms);
    A369976_terms = nt;
    A369976_cnt = c;
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n == 0) return 0;
    while (A369976_cnt < (size_t)n) {
        L = L ? L * 2 : 4096;
        A369976_build(L);
    }
    return (seq_t)A369976_terms[n - 1];
}
