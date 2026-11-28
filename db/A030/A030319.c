/*
 * A030319  Position of n-th 1 in A030317.
 * https://oeis.org/A030319
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position of the n-th 1 in the concatenated binary
 *            expansions of the odd numbers 1,3,5,... (scan by odd number,
 *            counting ones)
 * Range:     u8 n <= 162, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
    {
        return (seq_t)0;
    }

    idx_t odd = 1;
    idx_t pos = 0;   /* bits consumed before current odd */
    idx_t cnt = 0;   /* ones seen before current odd */

    while (1)
    {
        idx_t bl = 0;
        idx_t pc = 0;
        idx_t x = odd;
        while (x)
        {
            bl++;
            pc += (x & 1);
            x >>= 1;
        }
        if (cnt + pc >= n)
        {
            idx_t need = n - cnt;   /* which one within this number */
            idx_t i;
            for (i = 0; i < bl; i++)
            {
                if ((odd >> (bl - 1 - i)) & 1)
                {
                    need--;
                    if (need == 0)
                    {
                        return (seq_t)(pos + i + 1);
                    }
                }
            }
        }
        cnt += pc;
        pos += bl;
        odd += 2;
    }
}
