/*
 * A031289  Position of n-th 2 in A007376.
 * https://oeis.org/A031289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = position (offset 0) of the n-th digit 2 in the
 *            concatenation 0,1,2,3,... of decimal digits (A007376); found by
 *            scanning the integers in order
 * Range:     u8 n <= 24, u16 n <= 6672, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t pos = 0;
    idx_t count = 0;
    for (idx_t k = 0;; k++) {
        unsigned char buf[24];
        int len = 0;
        idx_t t = k;
        if (t == 0) {
            buf[len++] = 0;
        } else {
            while (t > 0) {
                buf[len++] = (unsigned char)(t % 10);
                t /= 10;
            }
        }
        for (int i = 0; i < len; i++) {
            if (buf[len - 1 - i] == 2) {
                count++;
                if (count == n) {
                    return (seq_t)(pos + (idx_t)i);
                }
            }
        }
        pos += (idx_t)len;
    }
}
