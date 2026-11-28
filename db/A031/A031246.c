/*
 * A031246  Length of n-th run of digit 4 in A031235.
 * https://oeis.org/A031246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 4's in the digit stream
 *            of A031235 (each m = 0,1,2,... written in base 5 with digits
 *            reversed, concatenated); computed by scanning that stream
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    idx_t cur = 0;
    for (uint64_t m = 0;; ++m) {
        uint64_t x = m;
        if (x == 0) {
            /* digit 0 ends any current run */
            if (cur > 0) {
                ++cnt;
                if (cnt == n) return (seq_t)cur;
                cur = 0;
            }
            continue;
        }
        while (x > 0) {
            unsigned d = (unsigned)(x % 5);
            x /= 5;
            if (d == 4) {
                ++cur;
            } else if (cur > 0) {
                ++cnt;
                if (cnt == n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
