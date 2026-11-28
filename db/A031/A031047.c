/*
 * A031047  Position of n-th 1 in A031045.
 * https://oeis.org/A031047
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based) of the n-th digit 1 in the stream
 *            formed by writing each r = 0,1,2,... in base 8 with least
 *            significant digit first (A031045); found by a direct scan
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    idx_t r = 0;
    for (;;) {
        if (r == 0) {
            pos++;
        } else {
            idx_t t = r;
            while (t > 0) {
                if ((t & 7) == 1) {
                    count++;
                    if (count == n)
                        return (seq_t)pos;
                }
                pos++;
                t >>= 3;
            }
        }
        r++;
    }
}
