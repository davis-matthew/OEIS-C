/*
 * A030358  Length of n-th run of digit 0 in A030353.
 * https://oeis.org/A030358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0s in the concatenation
 *            of base-3 expansions of 1,3,5,7,... (A030353); computed by
 *            scanning odd numbers in order and counting their internal zero
 *            runs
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
    idx_t m = 1;
    for (;; m += 2) {
        int d[64];
        int len = 0;
        idx_t t = m;
        while (t > 0) {
            d[len++] = (int)(t % 3);
            t /= 3;
        }
        /* scan from most significant digit */
        int i = len - 1;
        while (i >= 0) {
            if (d[i] == 0) {
                int run = 0;
                while (i >= 0 && d[i] == 0) {
                    run++;
                    i--;
                }
                count++;
                if (count == n)
                    return (seq_t)run;
            } else {
                i--;
            }
        }
    }
}
