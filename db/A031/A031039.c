/*
 * A031039  Position of n-th 3 in A031035.
 * https://oeis.org/A031039
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 3 in the base-8 Champernowne string
 *            1,2,3,...,7,10,11,... (A031035); computed by a linear scan
 * Range:     u8 n <= 30, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    idx_t k;
    for (k = 1;; ++k)
    {
        unsigned char digs[24];
        int len = 0;
        idx_t t = k;
        while (t > 0)
        {
            digs[len++] = (unsigned char)(t & 7);
            t >>= 3;
        }
        int i;
        for (i = len - 1; i >= 0; --i)
        {
            ++pos;
            if (digs[i] == 3)
            {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
    }
}
