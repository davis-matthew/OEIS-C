/*
 * A031003  Position of n-th 4 in A030998.
 * https://oeis.org/A031003
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the base-7 Champernowne
 *            digit string 0,1,2,...,(A030998, offset 0); found by a linear
 *            scan
 * Range:     u8 n <= 29, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;      /* position of the digit '0' of number 0 */
    idx_t count = 0;
    idx_t m = 0;
    while (1) {
        m++;
        unsigned char dg[64];
        int len = 0;
        idx_t t = m;
        while (t > 0) {
            dg[len++] = (unsigned char)(t % 7);
            t /= 7;
        }
        for (int i = len - 1; i >= 0; i--) {
            pos++;
            if (dg[i] == 4) {
                count++;
                if (count == n)
                    return (seq_t)pos;
            }
        }
    }
}
