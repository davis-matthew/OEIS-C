/*
 * A031249  a(n)=(# 2's)-(# 3's) in first n terms of A031235.
 * https://oeis.org/A031249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 2's) - (# of 3's) among the first n terms of
 *            A031235 (n written in base 5 with digits reversed, for n = 1, 2,
 *            3, ..., concatenated). Computed by direct scan
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t remaining = n;
    idx_t m = 1;
    while (remaining > 0) {
        idx_t x = m;
        while (x > 0 && remaining > 0) {
            unsigned d = (unsigned)(x % 5);
            if (d == 2) diff++;
            else if (d == 3) diff--;
            x /= 5;
            remaining--;
        }
        m++;
    }
    return (seq_t)diff;
}
