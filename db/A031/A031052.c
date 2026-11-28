/*
 * A031052  Position of n-th 6 in A031045.
 * https://oeis.org/A031052
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0, counting) of the n-th digit 6 in the
 *            concatenation over r = 0,1,2,... of the base-8 digits of r, each
 *            r written least-significant digit first; computed by direct scan
 * Range:     u8 n <= 21, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t pos = 0;
    for (idx_t r = 0; ; ++r) {
        idx_t t = r;
        do {
            if ((t & 7) == 6) {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
            ++pos;
            t >>= 3;
        } while (t > 0);
    }
}
