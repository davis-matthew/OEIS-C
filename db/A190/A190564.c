/*
 * A190564  Positions of 2 in A190561.
 * https://oeis.org/A190564
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 such that floor((4m+3)*sqrt(2)) -
 *            4*floor(m*sqrt(2)) - 4 = 2 (A190561(m) = 2); search with exact
 *            integer square roots
 * Range:     u8 none, u16 n <= 10, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    for (;;)
    {
        m++;
        seq_t t = (seq_t)4 * m + 3;
        seq_t first = isqrt_seq((seq_t)2 * t * t);
        seq_t second = isqrt_seq((seq_t)2 * m * m);
        seq_t v = first - (seq_t)4 * second;
        if (v == 6)
        {
            count++;
            if (count == n)
                return m;
        }
    }
}
