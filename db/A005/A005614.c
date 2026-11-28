/*
 * A005614  The binary complement of the infinite Fibonacci word A003849.
 *          Start with 1, apply 0->1, 1->10, iterate, take limit.
 * https://oeis.org/A005614
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, nice
 * Formula:   a(n) = floor((n+2)u) - floor((n+1)u), u = (sqrt(5)-1)/2 = phi - 1,
 *            each floor exact from a convergent with denominator near 2^64
 * Range:     u8 n <= 10945, u16 n <= 10945, u32 n <= 10945, u64 n <= 10945,
 *            u128 n <= 10945, big any n
 * Validated: full, pass, 10946 terms through n = 10945 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

/* The old code used u ~ 1597/2584, which goes wrong at n = 2582. */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t f2 = beatty_u64(m + 2, 7540113804746346429ULL, 12200160415121876738ULL, 1);
    uint64_t f1 = beatty_u64(m + 1, 7540113804746346429ULL, 12200160415121876738ULL, 1);
    return (seq_t)(f2 - f1);
}
