/*
 * A286988  Positions of 0 in A286987; complement of A286989.
 * https://oeis.org/A286988
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 4*n - floor(n*sqrt(2)) (complement Beatty sequence
 *            floor(n*(4-sqrt(2)))+1)
 * Range:     u8 n <= 11, u16 n <= 181, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A286988_fsqrt2(seq_t k)
{
    /* floor(k*sqrt(2)) = floor(sqrt(2*k*k)) */
    seq_t x = 2 * k * k;
    seq_t lo = 0, hi = k + k / 2 + 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n;
    return 4 * k - A286988_fsqrt2(k);
}
