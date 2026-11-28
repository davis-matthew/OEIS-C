/*
 * A030347  Length of n-th run of digit 1 in A030341.
 * https://oeis.org/A030347
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 1's in A030341 (base-3
 *            digits of 0,1,2,... each written least-significant digit first);
 *            computed by scanning the digit stream
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t run = 0;
    for (uint64_t m = 0;; ++m)
    {
        uint64_t t = m;
        int first = 1;
        while (t > 0 || first)
        {
            unsigned d = (unsigned)(t % 3);
            t /= 3;
            first = 0;
            if (d == 1)
            {
                ++run;
            }
            else if (run > 0)
            {
                ++count;
                if (count == n)
                    return (seq_t)run;
                run = 0;
            }
        }
    }
}
