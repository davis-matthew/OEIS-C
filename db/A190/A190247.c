/*
 * A190247  Positions of 1 in A190245; complement of A190246.
 * https://oeis.org/A190247
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(3*sqrt(2)*k) - floor(sqrt(2)*k) -
 *            floor(2*sqrt(2)*k) = 1 (search; floors via integer square roots)
 * Range:     u8 n <= 2, u16 n <= 31, u32 n <= 3861, u64 n <= 5500,
 *            u128 n <= 5500, big n <= 5257
 * Validated: full, timeout, 5257 terms through n = 5257 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Floor square root by binary search */
static seq_t A190247_floor_sqrt(seq_t x)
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

seq_t a(idx_t n)
{
    idx_t i = 0;
    idx_t cnt = 0;
    for (;;) {
        i++;
        seq_t sq = (seq_t)i * (seq_t)i;
        seq_t p = A190247_floor_sqrt((seq_t)2 * sq);
        seq_t q = A190247_floor_sqrt((seq_t)8 * sq);
        seq_t r = A190247_floor_sqrt((seq_t)18 * sq);
        if (r - p - q == 1) {
            cnt++;
            if (cnt == n)
                return (seq_t)i;
        }
    }
}
