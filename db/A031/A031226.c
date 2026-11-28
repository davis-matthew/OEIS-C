/*
 * A031226  Length of n-th run of digit 0 in A031219.
 * https://oeis.org/A031226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of n-th maximal run of 0s in the base-5
 *            Champernowne digits (A031219); computed by scanning base-5
 *            representations of m = 1, 2, 3, ... and counting zero runs
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t count = 0;
    for (unsigned long long m = 1;; ++m) {
        int d[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            d[len++] = (int)(t % 5ULL);
            t /= 5ULL;
        }
        int i = 0;
        while (i < len) {
            if (d[i] == 0) {
                int j = i;
                while (j < len && d[j] == 0) ++j;
                ++count;
                if (count == n) return (seq_t)(j - i);
                i = j;
            } else {
                ++i;
            }
        }
    }
}
