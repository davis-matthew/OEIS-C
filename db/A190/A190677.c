/*
 * A190677  Positions of 0 in A190676.
 * https://oeis.org/A190677
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190676(k) = 0, where A190676(k) =
 *            floor(3*k*sqrt(3)) - 3*floor(k*sqrt(3)); found by a linear scan
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190677_floor_sqrt(seq_t x)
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

static seq_t A190677_A190676_a(idx_t n)
{
    seq_t nn = (seq_t)n * (seq_t)n;
    seq_t t1 = A190677_floor_sqrt((seq_t)27 * nn);
    seq_t t2 = A190677_floor_sqrt((seq_t)3 * nn);
    return t1 - (seq_t)3 * t2;
}

seq_t a(idx_t n)
{
    idx_t k = 0;
    idx_t cnt = 0;
    if (n == 0) return 0;
    while (cnt < n)
    {
        k++;
        if (A190677_A190676_a(k) == 0)
            cnt++;
    }
    return (seq_t)k;
}
