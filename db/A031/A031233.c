/*
 * A031233  (# 2's)-(# 3's) in first n terms of A031219.
 * https://oeis.org/A031233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (#2's) - (#3's) among the first n digits of the base-5
 *            Champernowne word 1,2,3,4,10,11,... (A031219), computed by
 *            direct digit scan
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    long long diff = 0;
    unsigned long long remaining = (unsigned long long)n;
    unsigned long long m = 1;
    while (remaining > 0) {
        int d[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            d[len++] = (int)(t % 5ULL);
            t /= 5ULL;
        }
        for (int i = len - 1; i >= 0 && remaining > 0; --i) {
            if (d[i] == 2) diff++;
            else if (d[i] == 3) diff--;
            remaining--;
        }
        m++;
    }
    return (seq_t)diff;
}
