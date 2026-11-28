/*
 * A030599  Length of n-th run of digit 4 in A030588.
 * https://oeis.org/A030599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 4 in the base-6
 *            digits of the odd numbers 1,3,5,... written one after another
 *            (A030588). Found by direct scan. Every odd number ends in an odd
 *            digit, so no run crosses a number boundary
 * Range:     u8 n <= 57, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big n <= 17998
 * Validated: full, timeout, 17998 terms through n = 17998 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t odd = 1;
    for (;;) {
        int digs[128];
        int len = 0;
        seq_t t = odd;
        while (t > 0) {
            digs[len++] = (int)(t % 6);
            t /= 6;
        }
        /* scan from most significant digit to least */
        int run = 0;
        for (int i = len - 1; i >= -1; --i) {
            if (i >= 0 && digs[i] == 4) {
                ++run;
            } else {
                if (run > 0) {
                    ++count;
                    if (count == n) return (seq_t)run;
                    run = 0;
                }
            }
        }
        odd += 2;
    }
}
