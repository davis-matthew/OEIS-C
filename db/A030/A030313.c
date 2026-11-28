/*
 * A030313  Length of n-th run of 1's in A030308.
 * https://oeis.org/A030313
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of 1's in the sequence
 *            A030308 (concatenated reversed binary expansions of 0,1,2,...);
 *            computed by scanning the bits
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t cur = 0;
    /* row 0 is the single digit 0, which only terminates an empty run */
    for (idx_t m = 1;; ++m) {
        idx_t x = m;
        while (x) {
            if (x & 1) {
                ++cur;
            } else if (cur > 0) {
                ++count;
                if (count == n) return (seq_t)cur;
                cur = 0;
            }
            x >>= 1;
        }
    }
}
