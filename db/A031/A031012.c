/*
 * A031012  Position of n-th 4 in A031007.
 * https://oeis.org/A031012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based) of the n-th 4 in A031007, found by
 *            scanning rows k = 0,1,2,... and emitting the base-7 digits of k
 *            from least significant first
 * Range:     u8 n <= 29, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t pos = 0, count = 0, row = 0;
    while (1) {
        idx_t x = row;
        do {
            if (x % 7 == 4) {
                ++count;
                if (count == n) return (seq_t)pos;
            }
            ++pos;
            x /= 7;
        } while (x > 0);
        ++row;
    }
}
