/*
 * A031266  a(n)=(# 1's)-(# 2's) in first n terms of A031253.
 * https://oeis.org/A031266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 2's) among the first n digits of
 *            A031253, where A031253 is the concatenation of the base-5
 *            expansions of 1,3,5,7,
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    idx_t pos = 0;
    long long diff = 0;

    for (idx_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        idx_t tmp = odd;
        do {
            digs[len++] = (unsigned char)(tmp % 5);
            tmp /= 5;
        } while (tmp != 0);

        for (int i = len; i > 0; --i) {
            unsigned char d = digs[i - 1];
            if (d == 1) ++diff;
            else if (d == 2) --diff;
            ++pos;
            if (pos == n) {
                return (seq_t)diff;
            }
        }
    }
}
