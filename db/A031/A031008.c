/*
 * A031008  Position of n-th 0 in A031007.
 * https://oeis.org/A031008
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position (0-based) of the n-th 0 in A031007, found by
 *            scanning rows m = 0, 1, 2, ... (base-7 digits of m, least
 *            significant first) and counting zero digits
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
        if (row == 0) {
            ++cnt;
            if (cnt == n) return (seq_t)pos;
            pos += 1;
            continue;
        }
        idx_t x = row, i = 0;
        while (x > 0) {
            if (x % 7 == 0) {
                ++cnt;
                if (cnt == n) return (seq_t)(pos + i);
            }
            x /= 7;
            ++i;
        }
        pos += i;
    }
}
