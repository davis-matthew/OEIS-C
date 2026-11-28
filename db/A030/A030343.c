/*
 * A030343  Position of n-th 1 in A030341.
 * https://oeis.org/A030343
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0-based position of the n-th digit 1 in A030341 (base-3
 *            digits of 0,1,2,... each written least-significant first);
 *            computed by direct scan
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    for (idx_t m = 0;; ++m)
    {
        if (m == 0)
        {
            ++pos;
            continue;
        }
        idx_t t = m;
        while (t)
        {
            if (t % 3 == 1)
            {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
            ++pos;
            t /= 3;
        }
    }
}
