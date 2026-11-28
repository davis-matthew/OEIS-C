/*
 * A030398  a(n)=(# 2's)-(# 3's) in first n terms of A030386.
 * https://oeis.org/A030398
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 2's) - (# of 3's) among the first n digits of the
 *            stream of base-4 expansions of 1,2,3,... each written
 *            least-significant digit first (A030386 read from 1). Computed by
 *            direct scan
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
    long long diff = 0;
    idx_t remaining = n;
    idx_t num = 1;
    while (remaining > 0) {
        idx_t t = num;
        while (t > 0 && remaining > 0) {
            unsigned d = (unsigned)(t % 4);
            if (d == 2) diff++;
            else if (d == 3) diff--;
            t /= 4;
            remaining--;
        }
        num++;
    }
    return (seq_t)diff;
}
