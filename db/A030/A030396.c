/*
 * A030396  a(n)=(# 1's)-(# 0's) in first n terms of A030386.
 * https://oeis.org/A030396
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# 1's) - (# 0's) among the first n digits of A030386,
 *            where the digit stream is the base-4 digits of 1,2,3,... each
 *            written least significant digit first. Computed by direct scan
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t count = 0;
    idx_t num = 1;
    while (count < n) {
        idx_t t = num;
        do {
            unsigned d = (unsigned)(t % 4);
            if (d == 1) diff++;
            else if (d == 0) diff--;
            t /= 4;
            count++;
        } while (t > 0 && count < n);
        num++;
    }
    return (seq_t)diff;
}
