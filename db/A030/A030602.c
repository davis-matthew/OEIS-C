/*
 * A030602  a(n)=(# 1's)-(# 2's) in first n terms of A030588.
 * https://oeis.org/A030602
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# 1's) - (# 2's) among the first n base-6 digits of the
 *            concatenation of odd numbers (A030588)
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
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
        unsigned char digs[64];
        int len = 0;
        uint64_t t = odd;
        while (t > 0) {
            digs[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        /* digs[len-1] is most significant */
        int i;
        for (i = len - 1; i >= 0 && remaining > 0; --i) {
            if (digs[i] == 1) diff++;
            else if (digs[i] == 2) diff--;
            --remaining;
        }
        odd += 2;
    }
    return (seq_t)diff;
}
