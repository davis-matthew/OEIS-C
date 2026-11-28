/*
 * A031036  Position of the n-th 0 in A031035.
 * https://oeis.org/A031036
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A031035 (octal Champernowne
 *            digits); computed by scanning the integers k = 1, 2, 3, ... in
 *            base 8
 * Range:     u8 n <= 21, u16 n <= 6771, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    idx_t k = 1;
    while (1) {
        int d[32];
        int len = 0;
        idx_t t = k;
        while (t > 0) {
            d[len++] = (int)(t % 8);
            t /= 8;
        }
        for (int i = len - 1; i >= 0; --i) {
            ++pos;
            if (d[i] == 0) {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
        ++k;
    }
}
