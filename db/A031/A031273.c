/*
 * A031273  Position of n-th 3 in A031269.
 * https://oeis.org/A031273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the base-5 concatenation
 *            of Fibonacci numbers F(2), F(3), ... (A031269); computed by
 *            scanning digits
 * Range:     u8 n <= 6, u16 n <= 16, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cap = 256;
    unsigned char *buf = (unsigned char *)malloc(cap);
    seq_t f_prev = 1, f_cur = 1;
    idx_t pos = 0, cnt = 0;
    while (true) {
        size_t len = 0;
        seq_t t = f_cur;
        while (t != 0) {
            if (len == cap) {
                cap *= 2;
                buf = (unsigned char *)realloc(buf, cap);
            }
            buf[len++] = (unsigned char)(t % 5);
            t /= 5;
        }
        if (len == 0) {
            buf[0] = 0;
            len = 1;
        }
        for (size_t i = len; i > 0; i--) {
            pos++;
            if (buf[i - 1] == 3) {
                cnt++;
                if (cnt == n) {
                    free(buf);
                    return (seq_t)pos;
                }
            }
        }
        seq_t nx = f_prev + f_cur;
        f_prev = f_cur;
        f_cur = nx;
    }
}
