/*
 * A031229  Length of n-th run of digit 3 in A031219.
 * https://oeis.org/A031229
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of n-th maximal run of digit 3 in the base-5
 *            Champernowne word A031219; computed by scanning the base-5
 *            expansions of 1,2,3,
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long long m = 1;
    unsigned long long run = 0;
    idx_t count = 0;
    for (;; m++) {
        unsigned char d[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            d[len++] = (unsigned char)(t % 5ULL);
            t /= 5ULL;
        }
        for (int i = len - 1; i >= 0; i--) {
            if (d[i] == 3) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
