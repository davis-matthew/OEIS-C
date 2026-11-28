/*
 * A030566  a(n)=(# 4's)-(# 5's) in first n terms of A030548.
 * https://oeis.org/A030566
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 4's) - (# of 5's) among the first n digits of
 *            A030548 (concatenation of 1, 2, 3, ... written in base 6).
 *            Computed by direct scan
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
    idx_t c4 = 0, c5 = 0;
    idx_t remaining = n;
    uint64_t k = 1;
    while (remaining > 0) {
        unsigned char buf[70];
        int len = 0;
        uint64_t t = k;
        while (t > 0) {
            buf[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        /* buf holds digits least significant first; read from the end */
        for (int i = len - 1; i >= 0 && remaining > 0; --i) {
            if (buf[i] == 4) ++c4;
            else if (buf[i] == 5) ++c5;
            --remaining;
        }
        ++k;
    }
    return (seq_t)c4 - (seq_t)c5;
}
