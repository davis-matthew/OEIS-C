/*
 * A188438  Positions of 1 in A188436; complement of A188437.
 * https://oeis.org/A188438
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A188012(n+1) = 3*floor(n*phi) + 2*n + 3, phi =
 *            (1+sqrt(5))/2; floor(n*phi) = floor((n + floor(sqrt(5*n^2)))/2)
 * Range:     u8 n <= 7, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188438_isqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t lo = 0, hi = 1;
    while (hi <= x / hi)
        hi <<= 1;
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid <= x / mid)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n;
    seq_t s = A188438_isqrt((seq_t)5 * k * k);
    seq_t fl = (k + s) / 2;
    return (seq_t)3 * fl + (seq_t)2 * k + (seq_t)3;
}
