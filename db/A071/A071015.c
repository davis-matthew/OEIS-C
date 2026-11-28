/*
 * A071015  Inverse binomial transform of A002487.
 * https://oeis.org/A071015
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n-1} (-1)^(n-1-k) * binomial(n-1,k) *
 *            A002487(k+2), with A002487(0)=0, A002487(1)=1,
 *            A002487(2n)=A002487(n), A002487(2n+1)=A002487(n)+A002487(n+1)
 * Range:     i8 n <= 8, i16 n <= 15, i32 n <= 30, i64 n <= 34, i128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A002487_stern(idx_t n) {
    seq_t x = 1, y = 0;
    while (n > 0) {
        if (n & 1) y += x; else x += y;
        n >>= 1;
    }
    return y;
}

seq_t a(idx_t n) {
    idx_t m = n - 1;
    seq_t c = 1;
    seq_t sum = 0;
    for (idx_t k = 0; k <= m; k++) {
        seq_t term = c * A002487_stern(k + 2);
        if (((m - k) & 1) != 0) sum -= term; else sum += term;
        if (k < m) {
            c = c * (seq_t)(m - k) / (seq_t)(k + 1);
        }
    }
    return sum;
}
