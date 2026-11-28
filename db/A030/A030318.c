/*
 * A030318  Position of n-th 0 in A030317.
 * https://oeis.org/A030318
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the concatenation of binary
 *            expansions of 1,3,5,7,... (A030317); found by direct scan
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t odd = 1;
    idx_t bits = 0;
    idx_t zeros = 0;
    if (n == 0)
    {
        return (seq_t)0;
    }
    while (1)
    {
        idx_t bl = 0;
        idx_t ones = 0;
        idx_t x = odd;
        while (x)
        {
            bl++;
            ones += x & 1;
            x >>= 1;
        }
        idx_t z = bl - ones;
        if (zeros + z >= n)
        {
            idx_t k = n - zeros;
            idx_t i;
            for (i = 0; i < bl; i++)
            {
                if (((odd >> (bl - 1 - i)) & 1) == 0)
                {
                    k--;
                    if (k == 0)
                    {
                        return (seq_t)(bits + i + 1);
                    }
                }
            }
        }
        zeros += z;
        bits += bl;
        odd += 2;
    }
}
