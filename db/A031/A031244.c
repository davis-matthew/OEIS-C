/*
 * A031244  Length of n-th run of digit 2 in A031235.
 * https://oeis.org/A031244
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the digit
 *            stream A031235 (each m >= 0 written in base 5, digits reversed,
 *            concatenated); computed by scanning the stream
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    idx_t cur = 0;
    for (idx_t m = 0;; ++m) {
        idx_t x = m;
        do {
            idx_t d = x % 5;
            x /= 5;
            if (d == 2) {
                ++cur;
            } else if (cur > 0) {
                ++cnt;
                if (cnt == n) return (seq_t)cur;
                cur = 0;
            }
        } while (x > 0);
    }
}
