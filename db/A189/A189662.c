/*
 * A189662  Positions of 0 in A189661; complement of A026356.
 * https://oeis.org/A189662
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = floor((n-1)*phi) + 2 for n >= 2, phi =
 *            (1+sqrt(5))/2
 * Range:     u8 n <= 8, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A189662_isqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t lo = 1, hi = x / 2 + 1;
    if (hi > 3000000000ULL && x > 0) {
        /* tighter bound is unnecessary; division test avoids overflow */
    }
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    seq_t m = (seq_t)n - 1;
    seq_t s = A189662_isqrt((seq_t)5 * m * m);   /* floor(m*sqrt(5)) */
    return (m + s) / 2 + 2;
}
