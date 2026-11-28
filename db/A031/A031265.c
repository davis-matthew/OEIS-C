/*
 * A031265  a(n)=(# 1's)-(# 0's) in first n terms of A031253.
 * https://oeis.org/A031265
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (number of 1's) - (number of 0's) among the first n
 *            digits of A031253, the base-5 expansions of 1,3,5,7,...
 *            concatenated
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t pos = 0;
    for (uint64_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        uint64_t t = odd;
        do {
            digs[len++] = (unsigned char)(t % 5);
            t /= 5;
        } while (t != 0);
        for (int i = len; i > 0; --i) {
            if (pos == n) return (seq_t)diff;
            ++pos;
            if (digs[i - 1] == 1) ++diff;
            else if (digs[i - 1] == 0) --diff;
        }
        if (pos == n) return (seq_t)diff;
    }
}
