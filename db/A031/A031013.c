/*
 * A031013  Position of n-th 5 in A031007.
 * https://oeis.org/A031013
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0-based position of the n-th digit 5 in A031007 (rows =
 *            base-7 digits of k reversed, k = 0,1,2,...); found by scanning
 *            rows
 * Range:     u8 n <= 29, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031013_scan(idx_t n) {
    idx_t pos = 0;
    idx_t row = 0;
    idx_t remaining = n;
    while (1) {
        idx_t x = row;
        idx_t i = 0;
        if (x == 0) {
            i = 1;
        } else {
            while (x > 0) {
                if (x % 7 == 5) {
                    if (--remaining == 0) {
                        return (seq_t)(pos + i);
                    }
                }
                x /= 7;
                ++i;
            }
        }
        pos += i;
        ++row;
    }
}

seq_t a(idx_t n) {
    return A031013_scan(n);
}
