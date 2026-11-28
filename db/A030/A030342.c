/*
 * A030342  Position of n-th 0 in A030341.
 * https://oeis.org/A030342
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position (offset 0) of the n-th 0 in the base-3
 *            little-endian digit concatenation A030341; found by scanning 0,
 *            1, 2,
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t cnt = 0;
    for (idx_t m = 0;; ++m)
    {
        if (m == 0)
        {
            ++cnt;
            if (cnt == n)
                return (seq_t)pos;
            pos += 1;
            continue;
        }
        idx_t t = m;
        idx_t k = 0;
        while (t)
        {
            if (t % 3 == 0)
            {
                ++cnt;
                if (cnt == n)
                    return (seq_t)(pos + k);
            }
            t /= 3;
            ++k;
        }
        pos += k;
    }
}
