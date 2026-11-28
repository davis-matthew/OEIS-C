/*
 * A031243  Length of n-th run of digit 1 in A031235.
 * https://oeis.org/A031243
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 1's in A031235 (digits
 *            of 0,1,2,... written in base 5, each reversed, concatenated);
 *            computed by streaming the digits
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
    idx_t m = 0;
    for (;;) {
        if (m == 0) {
            /* digit 0 ends any run */
            if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        } else {
            idx_t t = m;
            while (t > 0) {
                idx_t d = t % 5;
                t /= 5;
                if (d == 1) {
                    run++;
                } else if (run > 0) {
                    count++;
                    if (count == n) return (seq_t)run;
                    run = 0;
                }
            }
        }
        m++;
    }
}
