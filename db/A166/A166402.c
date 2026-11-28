/*
 * A166402  Composite terms of sequence A166401.
 * https://oeis.org/A166402
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th composite m such that, with d the largest divisor of
 *            m <= sqrt(m), d divides m/d (segmented sieve search, terms
 *            cached)
 * Range:     u8 n <= 29, u16 n <= 552, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A166402_BS (1u << 20)

static uint64_t *A166402_terms = 0;
static size_t A166402_cnt = 0, A166402_cap = 0;
static uint64_t A166402_next = 2;

static void A166402_push(uint64_t v)
{
    if (A166402_cnt == A166402_cap) {
        size_t nc = A166402_cap ? A166402_cap * 2 : 1024;
        A166402_terms = (uint64_t *)realloc(A166402_terms, nc * sizeof(uint64_t));
        A166402_cap = nc;
    }
    A166402_terms[A166402_cnt++] = v;
}

seq_t a(idx_t n)
{
    static uint32_t *best = 0;
    if (n < 1) return 0;
    if (!best) best = (uint32_t *)malloc(A166402_BS * sizeof(uint32_t));
    while (A166402_cnt < (size_t)n) {
        uint64_t lo = A166402_next, hi = lo + A166402_BS;
        memset(best, 0, A166402_BS * sizeof(uint32_t));
        for (uint64_t d = 2; d * d < hi; d++) {
            uint64_t s = d * d;
            if (s < lo) s = ((lo + d - 1) / d) * d;
            for (uint64_t m = s; m < hi; m += d) best[m - lo] = (uint32_t)d;
        }
        for (uint64_t m = lo; m < hi; m++) {
            uint64_t d = best[m - lo];
            if (d && ((m / d) % d) == 0) A166402_push(m);
        }
        A166402_next = hi;
    }
    return (seq_t)A166402_terms[n - 1];
}
