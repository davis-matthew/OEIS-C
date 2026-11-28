/*
 * A031239  Position of n-th 3 in A031235.
 * https://oeis.org/A031239
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based) of the n-th 3 in A031235, the
 *            concatenation of base-5 digit strings of m = 0, 1, 2, ... each
 *            written least-significant digit first; computed by a direct scan
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    uint64_t pos = 0;
    uint64_t cnt = 0;
    uint64_t m;
    for (m = 0;; ++m) {
        uint64_t x = m;
        if (x == 0) {
            pos++;
            continue;
        }
        while (x > 0) {
            if (x % 5 == 3) {
                cnt++;
                if (cnt == (uint64_t)n) return (seq_t)pos;
            }
            pos++;
            x /= 5;
        }
    }
}
