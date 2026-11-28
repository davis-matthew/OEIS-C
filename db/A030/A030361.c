/*
 * A030361  a(n)=(# 1's)-(# 0's) in first n terms of A030353.
 * https://oeis.org/A030361
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 0's) among the first n digits of the
 *            concatenated base-3 representations of 1, 3, 5, 7, ...
 *            (A030353); computed by direct scan, O(n)
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t remaining = n;
    uint64_t val = 1;
    while (remaining > 0) {
        int digs[64];
        int len = 0;
        uint64_t v = val;
        while (v > 0) {
            digs[len++] = (int)(v % 3);
            v /= 3;
        }
        /* digits most significant first */
        for (int i = len - 1; i >= 0 && remaining > 0; --i) {
            if (digs[i] == 1) diff++;
            else if (digs[i] == 0) diff--;
            remaining--;
        }
        val += 2;
    }
    return (seq_t)diff;
}
