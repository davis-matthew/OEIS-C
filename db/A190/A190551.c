/*
 * A190551  Positions of 1 in A190549.
 * https://oeis.org/A190551
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190549(m) = 1, where A190549(m) =
 *            floor(sqrt(2*(4m+1)^2)) - 4*floor(sqrt(2*m^2)) - 1. Computed by
 *            a linear search over m
 * Range:     u8 none, u16 n <= 11, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A190551_is_one(seq_t m)
{
    seq_t t = (seq_t)4 * m + (seq_t)1;
    seq_t p1 = isqrt_seq((seq_t)2 * t * t);
    seq_t p2 = isqrt_seq((seq_t)2 * m * m);
    return p1 - (seq_t)4 * p2 - (seq_t)1 == (seq_t)1;
}

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t count = 0;
    while (count < n)
    {
        m++;
        if (A190551_is_one(m))
            count++;
    }
    return m;
}
