/*
 * A031228  Length of n-th run of digit 2 in A031219.
 * https://oeis.org/A031228
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the base-5
 *            Champernowne word A031219 (found by scanning the digits of 1, 2,
 *            3, ... in base 5)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long long target = (unsigned long long)n;
    unsigned long long count = 0;
    unsigned long long run = 0;
    unsigned long long m;
    for (m = 1;; ++m) {
        int d[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            d[len++] = (int)(t % 5ULL);
            t /= 5ULL;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 2) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == target) return (seq_t)run;
                run = 0;
            }
        }
    }
}
