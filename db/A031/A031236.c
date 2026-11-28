/*
 * A031236  Position of n-th 0 in A031235.
 * https://oeis.org/A031236
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based) of the n-th 0 in A031235, the
 *            concatenation of the base-5 digits of m = 0, 1, 2, ... with each
 *            m's digits in reversed order; computed by direct scan
 * Range:     u8 n <= 35, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0, count = 0, m = 0;
    while (1) {
        idx_t t = m;
        idx_t j = 0;
        if (t == 0) {
            count++;
            if (count == n) return (seq_t)pos;
            pos += 1;
        } else {
            while (t > 0) {
                if (t % 5 == 0) {
                    count++;
                    if (count == n) return (seq_t)(pos + j);
                }
                t /= 5;
                j++;
            }
            pos += j;
        }
        m++;
    }
}
