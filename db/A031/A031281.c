/*
 * A031281  a(n)=(# 1's)-(# 0's) in first n terms of A031269.
 * https://oeis.org/A031281
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# 1's) - (# 0's) among the first n base-5 digits of the
 *            concatenation of base-5 expansions of F(2), F(3), F(4), ...
 *            (A031269)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t f_prev = 1, f_cur = 1;
    idx_t pos = 0;
    long long diff = 0;
    for (;;) {
        int digits[64];
        int len = 0;
        uint64_t t = f_cur;
        while (t != 0) {
            digits[len++] = (int)(t % 5);
            t /= 5;
        }
        /* digits are least significant first; order is irrelevant for counting
           unless we cut mid-number, so iterate most significant first */
        for (int i = len - 1; i >= 0; i--) {
            if (pos == n) return (seq_t)diff;
            if (digits[i] == 1) diff++;
            else if (digits[i] == 0) diff--;
            pos++;
        }
        if (pos == n) return (seq_t)diff;
        uint64_t nx = f_prev + f_cur;
        f_prev = f_cur;
        f_cur = nx;
    }
}
