/*
 * A195044  Complement of A196224.
 * https://oeis.org/A195044
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 such that m*(m+1) is NOT of the form
 *            4^k*(8*j+7) (search; complement of A196224)
 * Range:     u8 n <= 57, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        ++m;
        seq_t v = (seq_t)m * ((seq_t)m + 1);
        while (v % 4 == 0)
            v /= 4;
        if (v % 8 != 7)
            ++count;
    }
    return (seq_t)m;
}
