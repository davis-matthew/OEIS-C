/*
 * A031256  Position of n-th 2 in A031253.
 * https://oeis.org/A031256
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the string made by
 *            concatenating the base-5 representations of 1, 3, 5, 7, ...
 *            (A031253); computed by direct scan
 * Range:     u8 n <= 45, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    idx_t pos = 0;
    idx_t cnt = 0;

    for (uint64_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        uint64_t tmp = odd;
        do {
            digs[len++] = (unsigned char)(tmp % 5);
            tmp /= 5;
        } while (tmp != 0);

        for (int i = len; i > 0; --i) {
            ++pos;
            if (digs[i - 1] == 2) {
                ++cnt;
                if (cnt == n) return (seq_t)pos;
            }
        }
    }
}
