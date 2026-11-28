/*
 * A031224  Position of n-th 4 in A031219.
 * https://oeis.org/A031224
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 4 in the base-5 Champernowne digit
 *            string A031219; computed by scanning 1,2,3,... in base 5 and
 *            counting digits
 * Range:     u8 n <= 34, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long long target = (unsigned long long)n;
    unsigned long long pos = 0, cnt = 0, m;
    for (m = 1;; m++) {
        int digs[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            digs[len++] = (int)(t % 5ULL);
            t /= 5ULL;
        }
        for (int i = len - 1; i >= 0; i--) {
            pos++;
            if (digs[i] == 4) {
                cnt++;
                if (cnt == target) return (seq_t)pos;
            }
        }
    }
}
