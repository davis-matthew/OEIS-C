/*
 * A070949  Little Hankel transform of A002487.
 * https://oeis.org/A070949
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A002487(n+2)^2 - A002487(n+1)*A002487(n+3), where A002487
 *            is Stern's diatomic series: a(0)=0, a(1)=1, a(2n)=a(n),
 *            a(2n+1)=a(n)+a(n+1)
 * Range:     i8 n <= 40, i16 n <= 68, i32 n <= 68, i64 n <= 68, i128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002487_a(idx_t n) {
    seq_t x = 1, y = 0;
    while (n > 0) {
        if (n & 1) y += x;
        else x += y;
        n >>= 1;
    }
    return y;
}

seq_t a(idx_t n) {
    seq_t s1 = A002487_a(n + 1);
    seq_t s2 = A002487_a(n + 2);
    seq_t s3 = A002487_a(n + 3);
    return s2 * s2 - s1 * s3;
}
