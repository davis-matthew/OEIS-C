/*
 * A190670  Positions of 0 in A190669; complement of A190671.
 * https://oeis.org/A190670
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th m with A190669(m)=0, i.e.
 *            floor(2*m*sqrt(3)) even; found by a linear scan with an
 *            incremental integer sqrt
 * Range:     u8 n <= 2, u16 n <= 36, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s = 0;          /* floor(2*m*sqrt(3)) */
    seq_t m = 0;
    idx_t count = 0;
    while (count < n)
    {
        m++;
        seq_t t = m * m * (seq_t)12;
        s += 3;
        while ((s + 1) * (s + 1) <= t)
            s++;
        if ((s & 1) == 0)
            count++;
    }
    return m;
}
