/*
 * A031222  Position of n-th 2 in A031219.
 * https://oeis.org/A031222
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the base-5 Champernowne
 *            string A031219 (1,2,3,4,10,11,12,...); computed by scanning the
 *            base-5 expansions of 1,2,3,... and counting 2s
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long long pos = 0;
    unsigned long long count = 0;
    unsigned long long target = (unsigned long long)n;
    for (unsigned long long m = 1;; m++) {
        int d[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            d[len++] = (int)(t % 5ULL);
            t /= 5ULL;
        }
        for (int i = len - 1; i >= 0; i--) {
            pos++;
            if (d[i] == 2) {
                count++;
                if (count == target) return (seq_t)pos;
            }
        }
    }
}
