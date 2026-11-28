/*
 * A177511  A053735-perfect numbers.
 * https://oeis.org/A177511
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 1 with sum_{d|k, d<k} A053735(d) = A053735(k),
 *            A053735(k) = digit sum of k in base 3; found by a divisor sieve
 *            with doubling limit
 * Range:     u8 n <= 16, u16 n <= 2700, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A177511_terms = 0;
static uint64_t A177511_cnt = 0;

static void A177511_build(uint64_t limit)
{
    uint32_t *ds = (uint32_t *)malloc((limit + 1) * sizeof(uint32_t));
    uint32_t *sm = (uint32_t *)calloc(limit + 1, sizeof(uint32_t));
    uint64_t m, d, k;
    if (A177511_terms) free(A177511_terms);
    A177511_terms = (uint64_t *)malloc((limit + 1) * sizeof(uint64_t));
    A177511_cnt = 0;
    ds[0] = 0;
    for (m = 1; m <= limit; m++)
        ds[m] = ds[m / 3] + (uint32_t)(m % 3);
    for (d = 1; 2 * d <= limit; d++) {
        uint32_t v = ds[d];
        for (k = 2 * d; k <= limit; k += d)
            sm[k] += v;
    }
    for (m = 1; m <= limit; m++)
        if (sm[m] == ds[m])
            A177511_terms[A177511_cnt++] = m;
    free(ds);
    free(sm);
}

seq_t a(idx_t n)
{
    static uint64_t limit = 0;
    if (limit == 0) {
        limit = 4096;
        A177511_build(limit);
    }
    while (A177511_cnt < (uint64_t)n) {
        limit *= 2;
        A177511_build(limit);
    }
    return (seq_t)A177511_terms[n - 1];
}
