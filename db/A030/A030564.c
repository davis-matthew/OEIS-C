/*
 * A030564  (# 2's)-(# 3's) in first n terms of A030548.
 * https://oeis.org/A030564
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 2's) - (# of 3's) among the first n digits of the
 *            concatenation of base-6 representations of 1,2,3,... (A030548),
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
    idx_t c2 = 0, c3 = 0;
    idx_t remaining = n;
    uint64_t k = 1;
    while (remaining > 0) {
        unsigned char d[48];
        int len = 0;
        uint64_t t = k;
        while (t > 0) {
            d[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0 && remaining > 0; --i, --remaining) {
            if (d[i] == 2) ++c2;
            else if (d[i] == 3) ++c3;
        }
        ++k;
    }
    return (seq_t)(c2 - c3);
}
