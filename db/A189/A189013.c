/*
 * A189013  Positions of 1 in A189011; complement of A189012.
 * https://oeis.org/A189013
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A189011, found by scanning m =
 *            1, 2, 3, ... and testing each m with the A189011 rule
 *            (A189011(1) = 0; k = floor((sqrt(8m+1)-1)/2); A189011(m) =
 *            A189011(k) if m = k(k+1)/2, else 1 - A189011(k) with k the
 *            predecessor m - k)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A189013_isqrt(idx_t x)
{
    idx_t r = (idx_t)__builtin_sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static int A189013_bit(idx_t n)
{
    int flip = 0;
    while (n > 1) {
        idx_t t = 8 * n + 1;
        idx_t s = A189013_isqrt(t);
        idx_t tri = (s - 1) / 2;
        if (s * s == t) {
            n = tri;
        } else {
            n -= tri;
            flip ^= 1;
        }
    }
    return flip;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        if (A189013_bit(m)) count++;
    }
    return (seq_t)m;
}
