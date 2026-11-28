/*
 * A030346  Length of n-th run of digit 0 in A030341.
 * https://oeis.org/A030346
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0's in the
 *            concatenation of little-endian base-3 digits of 0,1,2,...;
 *            computed by scanning m = 0,1,2,... and counting zero runs in
 *            each base-3 representation (runs never cross number boundaries)
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t rem = n; /* runs still to skip, counting from 1 */
    idx_t m = 0;
    for (;;)
    {
        if (m == 0)
        {
            /* the single digit 0 forms a run of length 1 */
            if (rem == 1)
                return (seq_t)1;
            rem--;
        }
        else
        {
            idx_t t = m;
            idx_t run = 0;
            while (t)
            {
                if (t % 3 == 0)
                {
                    run++;
                }
                else
                {
                    if (run > 0)
                    {
                        if (rem == 1)
                            return (seq_t)run;
                        rem--;
                        run = 0;
                    }
                }
                t /= 3;
            }
            /* top digit is nonzero, so any trailing run was already closed */
        }
        m++;
    }
}
