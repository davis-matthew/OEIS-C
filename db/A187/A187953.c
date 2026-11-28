/*
 * A187953  Positions of 1 in A187948; complement of A187949.
 * https://oeis.org/A187953
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A187948, where A187948(m) =
 *            floor((m+6)*phi) - floor(m*phi) - 9, phi=(1+sqrt(5))/2; found by
 *            scanning m upward
 * Range:     u8 n <= 1, u16 n <= 76, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A187953_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

/* floor(m*phi) = floor((m + floor(sqrt(5 m^2)))/2) */
static seq_t A187953_floor_phi(seq_t m)
{
    seq_t s = A187953_floor_sqrt((seq_t)5 * m * m);
    return (m + s) / 2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t d = A187953_floor_phi(mm + 6) - A187953_floor_phi(mm);
        if (d == 10)
            count++;
    }
    return (seq_t)m;
}
