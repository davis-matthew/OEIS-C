/*
 * A030350  a(n) = (# 1's)-(# 2's) in first n terms of A030341.
 * https://oeis.org/A030350
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = (# 1's) - (# 2's) among the first n terms of A030341
 *            (base-3 digits of 0,1,2,..., each written least-significant
 *            digit first). Computed by direct scan
 * Range:     u8 n <= 2291, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long bal = 0;
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        if (m == 0)
        {
            /* digit 0 contributes nothing */
            ++count;
        }
        else
        {
            idx_t t = m;
            while (t && count < n)
            {
                unsigned d = (unsigned)(t % 3);
                if (d == 1)
                    ++bal;
                else if (d == 2)
                    --bal;
                t /= 3;
                ++count;
            }
        }
        ++m;
    }
    return (seq_t)bal;
}
