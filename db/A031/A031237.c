/*
 * A031237  Position of n-th 1 in A031235.
 * https://oeis.org/A031237
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index (0-based) of the n-th 1 in A031235, the base-5
 *            digits of m = 0,1,2,... each written least significant first and
 *            concatenated; found by a direct scan
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    for (idx_t m = 0; ; ++m) {
        idx_t t = m;
        do {
            if (t % 5 == 1) {
                ++count;
                if (count == n) return (seq_t)pos;
            }
            ++pos;
            t /= 5;
        } while (t > 0);
    }
}
