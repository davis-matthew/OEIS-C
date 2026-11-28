/*
 * A190463  Positions of 4 in A190457.
 * https://oeis.org/A190463
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index m>=1 with A190457(m) = 4, where A190457(m) =
 *            floor((4m+3)*phi) - 4*floor(m*phi) - 4; found by linear scan,
 *            floor(k*phi) = (k + floor(sqrt(5k^2)))/2
 * Range:     u8 none, u16 n <= 6, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A190463_fsqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi */
    while (hi - lo > 1)
    {
        seq_t mid = lo + ((hi - lo) >> 1);
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

static seq_t A190463_floor_phi(seq_t k)
{
    return (k + A190463_fsqrt((seq_t)5 * k * k)) / 2;
}

static bool A190463_is4(seq_t m)
{
    seq_t fn = A190463_floor_phi(m);
    seq_t fm = A190463_floor_phi((seq_t)4 * m + 3);
    return fm == (seq_t)4 * fn + 8;
}

seq_t a(idx_t n)
{
    static idx_t last_k = 0;
    static idx_t last_pos = 0;
    idx_t k = 0, pos = 0;
    if (last_k != 0 && last_k <= n)
    {
        k = last_k;
        pos = last_pos;
    }
    while (k < n)
    {
        pos++;
        if (A190463_is4((seq_t)pos))
            k++;
    }
    last_k = k;
    last_pos = pos;
    return (seq_t)pos;
}
