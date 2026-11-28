/*
 * A031282  a(n)=(# 1's)-(# 2's) in first n terms of A031269.
 * https://oeis.org/A031282
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (#1's) - (#2's) among the first n digits of A031269, the
 *            base-5 representations of F(2), F(3), ... concatenated (F(2)=1,
 *            F(3)=2, ...). Computed by direct digit generation
 * Range:     i8 n <= 87, i16 n <= 87, i32 n <= 87, i64 n <= 87, i128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    unsigned long long fp = 1, fc = 1;   /* F1, F2 */
    idx_t pos = 0;
    long long diff = 0;
    for (;;) {
        int digits[40];
        int len = 0;
        unsigned long long t = fc;
        while (t != 0) {
            digits[len++] = (int)(t % 5);
            t /= 5;
        }
        if (len == 0) digits[len++] = 0;
        for (int i = len - 1; i >= 0; i--) {
            if (digits[i] == 1) diff++;
            else if (digits[i] == 2) diff--;
            pos++;
            if (pos == n) return (seq_t)diff;
        }
        unsigned long long nx = fp + fc;
        fp = fc;
        fc = nx;
    }
}
