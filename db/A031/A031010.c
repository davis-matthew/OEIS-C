/*
 * A031010  Position of n-th 2 in A031007.
 * https://oeis.org/A031010
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index (offset 0) of the n-th digit 2 in A031007, found by
 *            scanning the reversed base-7 digit rows of 0,1,2,
 * Range:     u8 n <= 35, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t pos = 0;
    for (idx_t row = 0;; ++row) {
        idx_t tmp = row;
        do {
            if (tmp % 7 == 2) {
                ++count;
                if (count == n) return (seq_t)pos;
            }
            ++pos;
            tmp /= 7;
        } while (tmp > 0);
    }
}
