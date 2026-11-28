/*
 * A030390  Position of n-th 3 in A030386.
 * https://oeis.org/A030390
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0) of the n-th digit 3 in the
 *            concatenation of base-4 digit-reversed representations of
 *            0,1,2,... (A030386); computed by scanning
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
    idx_t num = 0;
    for (;;) {
        idx_t t = num;
        do {
            if ((t & 3) == 3) {
                count++;
                if (count == n) return (seq_t)pos;
            }
            pos++;
            t >>= 2;
        } while (t > 0);
        num++;
    }
}
