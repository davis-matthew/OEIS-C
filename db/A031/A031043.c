/*
 * A031043  Position of n-th 7 in A031035.
 * https://oeis.org/A031043
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 7 in the concatenation of the
 *            base-8 representations of 1, 2, 3, ... (A031035); found by
 *            direct scan
 * Range:     u8 n <= 21, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    idx_t pos = 0, count = 0, k = 1;
    for (;;) {
        unsigned char d[24];
        int len = 0;
        idx_t t = k;
        while (t > 0) {
            d[len++] = (unsigned char)(t & 7);
            t >>= 3;
        }
        for (int i = len - 1; i >= 0; --i) {
            ++pos;
            if (d[i] == 7) {
                ++count;
                if (count == n) return (seq_t)pos;
            }
        }
        ++k;
    }
}
