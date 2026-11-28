/*
 * A190706  Positions of 1 in A190704.
 * https://oeis.org/A190706
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index m with A190704(m) = 1, where A190704(m) =
 *            floor((4m+2)*sqrt(3)) - 4*floor(m*sqrt(3)) - 3; found by an
 *            incremental scan over m
 * Range:     u8 none, u16 n <= 9, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s = 0, t = 0;
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t ms = (seq_t)m;
        seq_t x = (seq_t)3 * ms * ms;
        while ((s + 1) * (s + 1) <= x)
            s++;
        seq_t u = (seq_t)4 * ms + (seq_t)2;
        seq_t y = (seq_t)3 * u * u;
        while ((t + 1) * (t + 1) <= y)
            t++;
        seq_t v = t - (seq_t)4 * s - (seq_t)3;
        if (v == 1)
            count++;
    }
    return (seq_t)m;
}
