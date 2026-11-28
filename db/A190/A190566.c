/*
 * A190566  Positions of 4 in A190561.
 * https://oeis.org/A190566
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th m>=1 with A190561(m)=4, where A190561(m) =
 *            floor((4m+3)*sqrt(2)) - 4*floor(m*sqrt(2)) - 4; found by linear
 *            scan
 * Range:     u8 none, u16 n <= 3, u32 n <= 702, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A190566_A190561_a(seq_t m)
{
    seq_t t = (seq_t)4 * m + 3;
    seq_t first = isqrt_seq((seq_t)2 * t * t);
    seq_t second = isqrt_seq((seq_t)2 * m * m);
    return first - (seq_t)4 * second - (seq_t)4;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        if (A190566_A190561_a(m) == (seq_t)4)
            count++;
    }
    return m;
}
