/*
 * A030601  a(n)=(# 1's)-(# 0's) in first n terms of A030588.
 * https://oeis.org/A030601
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 0's) among the first n base-6 digits
 *            of the concatenation of 1,3,5,7,... written in base 6 (A030588);
 *            computed by direct scan
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t ones = 0, zeros = 0, used = 0;
    idx_t odd = 1;
    while (used < n) {
        unsigned char d[64];
        int len = 0;
        idx_t t = odd;
        while (t > 0) {
            d[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0 && used < n; --i) {
            if (d[i] == 1) ++ones;
            else if (d[i] == 0) ++zeros;
            ++used;
        }
        odd += 2;
    }
    return (seq_t)(ones - zeros);
}
