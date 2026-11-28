/*
 * A031022  Position of n-th 3 in A031018.
 * https://oeis.org/A031022
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the concatenation of
 *            base-7 representations of 1,3,5,7,... (A031018); computed by
 *            direct scan
 * Range:     u8 n <= 49, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    idx_t odd = 1;
    for (;;) {
        int d[40];
        int len = 0;
        idx_t x = odd;
        do {
            d[len++] = (int)(x % 7);
            x /= 7;
        } while (x > 0);
        for (int i = len - 1; i >= 0; --i) {
            ++pos;
            if (d[i] == 3) {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
        odd += 2;
    }
}
