/*
 * A030603  (# 3's)-(# 4's) in first n terms of A030588.
 * https://oeis.org/A030603
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of digits 3) - (# of digits 4) among the first n
 *            base-6 digits of the odd numbers 1,3,5,7,... written in base 6
 *            and juxtaposed (A030588). Computed by direct scan
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t remaining = n;
    uint64_t odd = 1;

    while (remaining > 0) {
        int digs[40];
        int len = 0;
        uint64_t t = odd;
        do {
            digs[len++] = (int)(t % 6);
            t /= 6;
        } while (t > 0);

        /* digs[len-1] is the most significant digit */
        for (int i = len - 1; i >= 0 && remaining > 0; --i, --remaining) {
            if (digs[i] == 3) diff++;
            else if (digs[i] == 4) diff--;
        }
        odd += 2;
    }
    return (seq_t)diff;
}
