/*
 * A342649  Numbers k such that A238525(k) divides k.
 * https://oeis.org/A342649
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 2 such that r = k mod sopfr(k) is nonzero and r
 *            divides k (A238525(k) | k); computed by a sieve of sopfr with a
 *            doubling limit
 * Range:     u8 n <= 56, u16 n <= 4707, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A342649_terms = 0;
static size_t A342649_cnt = 0;

static void A342649_build(uint64_t limit)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)limit + 1, sizeof(uint32_t));
    uint64_t *sop = (uint64_t *)calloc((size_t)limit + 1, sizeof(uint64_t));
    uint64_t *out = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)limit + 1));
    size_t c = 0;
    uint64_t i, j;
    for (i = 2; i <= limit; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= limit; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
        sop[i] = sop[i / spf[i]] + spf[i];
        uint64_t r = i % sop[i];
        if (r != 0 && i % r == 0)
            out[c++] = i;
    }
    free(spf);
    free(sop);
    free(A342649_terms);
    A342649_terms = out;
    A342649_cnt = c;
}

seq_t a(idx_t n)
{
    static uint64_t limit = 0;
    if (limit == 0) {
        limit = 1024;
        A342649_build(limit);
    }
    while (A342649_cnt < (size_t)n) {
        limit *= 2;
        A342649_build(limit);
    }
    return (seq_t)A342649_terms[n - 1];
}
