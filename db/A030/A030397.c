/*
 * A030397  a(n)=(# 1's)-(# 2's) in first n terms of A030386.
 * https://oeis.org/A030397
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 2's) among the first n terms of
 *            A030386, i.e. the digit stream of the base-4 reversals of 1, 2,
 *            3, ...; computed by direct scan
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
    idx_t remaining = n;
    idx_t num = 1;
    while (remaining > 0) {
        idx_t t = num;
        while (t > 0 && remaining > 0) {
            unsigned d = (unsigned)(t & 3);
            if (d == 1) diff++;
            else if (d == 2) diff--;
            t >>= 2;
            remaining--;
        }
        num++;
    }
    return (seq_t)diff;
}
