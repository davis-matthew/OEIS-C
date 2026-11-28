/*
 * A190563  Positions of 1 in A190561.
 * https://oeis.org/A190563
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190561, where A190561(m) =
 *            floor((4m+3)*sqrt(2)) - 4*floor(m*sqrt(2)) - 4; found by
 *            scanning m upward with incremental integer square roots
 * Range:     u8 n <= 1, u16 n <= 12, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t f = 0, g = 0;
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t nn = (seq_t)2 * mm * mm;
        while ((f + 1) * (f + 1) <= nn)
            f++;
        seq_t t = (seq_t)4 * mm + 3;
        seq_t tt = (seq_t)2 * t * t;
        while ((g + 1) * (g + 1) <= tt)
            g++;
        seq_t val = g - (seq_t)4 * f - 4;
        if (val == 1)
            count++;
    }
    return (seq_t)m;
}
