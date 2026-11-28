/*
 * A031234  (# 3's)-(# 4's) in first n terms of A031219.
 * https://oeis.org/A031234
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (number of 3's) - (number of 4's) among the first n
 *            digits of A031219 (base-5 Champernowne digits)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long long v = 1;
    unsigned long long consumed = 0;
    long long diff = 0;
    while (consumed < n) {
        int d[40];
        int len = 0;
        unsigned long long t = v;
        while (t > 0) {
            d[len++] = (int)(t % 5ULL);
            t /= 5ULL;
        }
        for (int i = len - 1; i >= 0 && consumed < n; --i) {
            if (d[i] == 3) diff++;
            else if (d[i] == 4) diff--;
            consumed++;
        }
        v++;
    }
    return (seq_t)diff;
}
