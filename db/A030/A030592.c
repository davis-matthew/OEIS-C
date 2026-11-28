/*
 * A030592  Position of n-th 3 in A030588.
 * https://oeis.org/A030592
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the concatenation of
 *            base-6 representations of the odd numbers 1, 3, 5, ...
 *            (A030588); computed by a linear scan
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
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
    while (1) {
        int buf[48];
        int len = 0;
        idx_t t = odd;
        while (t > 0) {
            buf[len++] = (int)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0; --i) {
            ++pos;
            if (buf[i] == 3) {
                ++count;
                if (count == n) {
                    return (seq_t)pos;
                }
            }
        }
        odd += 2;
    }
}
