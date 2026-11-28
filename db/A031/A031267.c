/*
 * A031267  (# 2's)-(# 3's) in first n terms of A031253.
 * https://oeis.org/A031267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (number of 2's) - (number of 3's) among the first n
 *            digits of A031253 (concatenated base-5 expansions of
 *            1,3,5,7,...)
 * Range:     i8 n <= 73, i16 n <= 73, i32 n <= 73, i64 n <= 73, i128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t pos = 0;
    seq_t cnt = 0;
    for (uint64_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        uint64_t t = odd;
        do {
            digs[len++] = (unsigned char)(t % 5);
            t /= 5;
        } while (t != 0);
        for (int i = len; i > 0; --i) {
            unsigned char d = digs[i - 1];
            if (d == 2) cnt++;
            else if (d == 3) cnt--;
            ++pos;
            if (pos == n) return cnt;
        }
    }
}
