/*
 * A348824  Numbers in array A327259 that do not have a unique decomposition
 *          into numbers of A327261.
 * https://oeis.org/A348824
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m with at least two distinct multisets of
 *            A327261 terms whose product under T(i,j)=A327259 equals m;
 *            computed by a sieve of the A327261 terms plus a knapsack-style
 *            count of factorizations (saturating at 2), doubling the limit as
 *            needed
 * Range:     u8 n <= 17, u16 n <= 1256, u32 n <= 1256, u64 n <= 1256,
 *            u128 n <= 1256, big any n
 * Validated: full, pass, 1256 terms through n = 1256 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A348824_terms = 0;
static uint64_t A348824_cnt = 0;
static uint64_t A348824_L = 0;

static uint64_t A348824_T(uint64_t n, uint64_t k)
{
    if ((n & 1) == 0) {
        if ((k & 1) == 0) return 2 * n * k;
        return n * (2 * k - 1);
    } else {
        if ((k & 1) == 0) return k * (2 * n - 1);
        return 2 * n * k - n - k + 1;
    }
}

static void A348824_build(uint64_t L)
{
    uint64_t n, k, v, p, m, c;
    unsigned char *comp = (unsigned char *)calloc((size_t)(L + 1), 1);
    unsigned char *ways = (unsigned char *)calloc((size_t)(L + 1), 1);
    for (n = 2; ; n++) {
        if (A348824_T(n, 2) > L) break;
        for (k = 2; ; k++) {
            v = A348824_T(n, k);
            if (v > L) break;
            comp[v] = 1;
        }
    }
    ways[1] = 1;
    for (p = 2; p <= L; p++) {
        if (comp[p]) continue;
        for (m = 1; ; m++) {
            v = A348824_T(m, p);
            if (v > L) break;
            c = (uint64_t)ways[v] + ways[m];
            ways[v] = (unsigned char)(c > 2 ? 2 : c);
        }
    }
    if (A348824_terms) free(A348824_terms);
    A348824_terms = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(L + 1));
    A348824_cnt = 0;
    for (m = 2; m <= L; m++)
        if (ways[m] >= 2) A348824_terms[A348824_cnt++] = m;
    A348824_L = L;
    free(comp);
    free(ways);
}

seq_t a(idx_t n)
{
    if (A348824_L == 0) A348824_build((uint64_t)n * 8 + 512);
    while (A348824_cnt < (uint64_t)n) A348824_build(A348824_L * 2);
    return (seq_t)A348824_terms[n - 1];
}
