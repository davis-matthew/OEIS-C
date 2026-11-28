/*
 * A190484  Positions of 0 in A190483.
 * https://oeis.org/A190484
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A190483, where A190483(m) =
 *            floor((2m+1)*sqrt(2)) - 2*floor(m*sqrt(2)) - 1; found by a
 *            linear scan with incremental integer square roots
 * Range:     u8 n <= 2, u16 n <= 26, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s = 0;   /* floor(m*sqrt(2)) */
    seq_t t = 1;   /* floor((2m+1)*sqrt(2)) */
    idx_t count = 0;
    seq_t m = 0;
    while (1)
    {
        m++;
        seq_t m2 = (seq_t)2 * m * m;
        s = s + 1;
        if ((s + 1) * (s + 1) <= m2)
            s++;
        seq_t q = (seq_t)2 * m + 1;
        seq_t q2 = (seq_t)2 * q * q;
        t = t + 2;
        while ((t + 1) * (t + 1) <= q2)
            t++;
        if (t - (seq_t)2 * s - 1 == 0)
        {
            count++;
            if (count == n)
                return m;
        }
    }
}
