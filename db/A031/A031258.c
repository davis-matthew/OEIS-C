/*
 * A031258  Position of n-th 4 in A031253.
 * https://oeis.org/A031258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of
 *            base-5 representations of 1,3,5,7,... (A031253); computed by
 *            direct scan
 * Range:     u8 n <= 43, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    idx_t pos = 0;
    idx_t count = 0;

    for (idx_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        idx_t tmp = odd;
        do {
            digs[len++] = (unsigned char)(tmp % 5);
            tmp /= 5;
        } while (tmp != 0);

        for (int i = len; i > 0; --i) {
            ++pos;
            if (digs[i - 1] == 4) {
                ++count;
                if (count == n) return (seq_t)pos;
            }
        }
    }
}
