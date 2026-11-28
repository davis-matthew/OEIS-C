/*
 * A191338  Positions of 1 in A191336.
 * https://oeis.org/A191338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A191336(k) = 1, where A191336(k) =
 *            ([k*sqrt(3)] mod 2) + ([k*(3+sqrt(3))/2] mod 2); found by linear
 *            scan
 * Range:     u8 n <= 6, u16 n <= 75, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Floor square root by binary search */
static seq_t A191338_floor_sqrt(seq_t x)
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

static seq_t A191338_A191336(seq_t k)
{
    seq_t a_n = A191338_floor_sqrt(k * k * (seq_t)3);
    seq_t b_n = ((seq_t)3 * k + a_n) / (seq_t)2;
    return (a_n & (seq_t)1) + (b_n & (seq_t)1);
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        if (A191338_A191336(k) == (seq_t)1)
            count++;
    }
    return k;
}
