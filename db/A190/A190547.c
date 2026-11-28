/*
 * A190547  Positions of 2 in A190544.
 * https://oeis.org/A190547
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th term equal to 2 in A190544, where
 *            A190544(m) = floor(4*m*sqrt(2)) - 4*floor(m*sqrt(2)); computed
 *            by a linear scan with exact integer comparisons
 * Range:     u8 none, u16 n <= 11, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = 1;
    seq_t s = 1; /* floor(m*sqrt(2)) */
    idx_t cnt = 0;
    for (;;)
    {
        seq_t m2 = m * m;
        seq_t t2 = (seq_t)32 * m2;
        seq_t base = (seq_t)4 * s;
        int d = 0;
        for (int k = 1; k <= 3; k++)
        {
            seq_t v = base + (seq_t)k;
            if (v * v <= t2)
                d++;
        }
        if (d == 2)
        {
            cnt++;
            if (cnt == n)
                return m;
        }
        m++;
        s += 1;
        {
            seq_t q = s + 1;
            if (q * q <= (seq_t)2 * m * m)
                s++;
        }
    }
}
