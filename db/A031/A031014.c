/*
 * A031014  Position of n-th 6 in A031007.
 * https://oeis.org/A031014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0) of the n-th 6 in A031007, the
 *            concatenation of base-7 digit-reversed rows for 0,1,2,...;
 *            computed by direct scan
 * Range:     u8 n <= 28, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t pos = 0, cnt = 0;
    for (idx_t row = 0;; ++row) {
        idx_t x = row;
        if (x == 0) { ++pos; continue; }
        while (x > 0) {
            if (x % 7 == 6) {
                ++cnt;
                if (cnt == n) return (seq_t)pos;
            }
            ++pos;
            x /= 7;
        }
    }
}
