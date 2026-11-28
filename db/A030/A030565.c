/*
 * A030565  (# 3's)-(# 4's) in first n terms of A030548.
 * https://oeis.org/A030565
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 3's) - (# of 4's) among the first n digits of
 *            A030548 (base-6 expansions of 1,2,3,... concatenated); computed
 *            by direct scan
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
    idx_t c3 = 0, c4 = 0;
    idx_t remaining = n;
    idx_t m = 1;
    while (remaining > 0) {
        unsigned char buf[64];
        int len = 0;
        idx_t t = m;
        while (t > 0) {
            buf[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        /* buf[len-1] is the most significant digit */
        for (int i = len - 1; i >= 0 && remaining > 0; --i, --remaining) {
            if (buf[i] == 3) ++c3;
            else if (buf[i] == 4) ++c4;
        }
        ++m;
    }
    return (seq_t)c3 - (seq_t)c4;
}
