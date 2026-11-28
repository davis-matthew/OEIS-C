/*
 * A030389  Position of n-th 2 in A030386.
 * https://oeis.org/A030389
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0-based position of the n-th digit 2 in the concatenation
 *            of base-4 digit-reversals of 0,1,2,... (A030386); computed by
 *            direct scan
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t pos = 0;
    idx_t num = 0;
    while (1) {
        idx_t t = num;
        do {
            if ((t & 3) == 2) {
                count++;
                if (count == n) return (seq_t)pos;
            }
            pos++;
            t >>= 2;
        } while (t > 0);
        num++;
    }
}
