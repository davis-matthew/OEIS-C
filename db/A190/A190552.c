/*
 * A190552  Positions of 2 in A190549.
 * https://oeis.org/A190552
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190549(k) = 2, where A190549(k) =
 *            floor(sqrt(2*(4k+1)^2)) - 4*floor(sqrt(2*k^2)) - 1. Found by a
 *            linear scan over k
 * Range:     u8 n <= 1, u16 n <= 12, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190552_isqrt(seq_t x)
{
    seq_t lo, hi = 1;
    while (hi <= x / hi)
        hi <<= 1;
    lo = hi >> 1;
    if (lo == 0) lo = 1;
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

static seq_t A190552_A190549(seq_t k)
{
    seq_t t = (seq_t)4 * k + 1;
    seq_t p1 = A190552_isqrt((seq_t)2 * t * t);
    seq_t p2 = A190552_isqrt((seq_t)2 * k * k);
    return p1 - (seq_t)4 * p2 - 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        if (A190552_A190549(k) == 2)
            count++;
    }
    return k;
}
