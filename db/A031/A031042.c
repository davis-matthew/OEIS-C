/*
 * A031042  Position of n-th 6 in A031035.
 * https://oeis.org/A031042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 6 in the base-8 Champernowne
 *            sequence A031035 (concatenated octal representations of 1, 2, 3,
 *            ...); computed by a linear scan over the concatenation
 * Range:     u8 n <= 21, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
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
    idx_t k = 1;
    while (1)
    {
        unsigned char d[24];
        int len = 0;
        idx_t t = k;
        while (t > 0)
        {
            d[len++] = (unsigned char)(t % 8);
            t /= 8;
        }
        for (int i = len - 1; i >= 0; --i)
        {
            ++pos;
            if (d[i] == 6)
            {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
        ++k;
    }
}
