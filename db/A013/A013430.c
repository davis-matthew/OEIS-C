/*
 * A013430  Expansion of e.g.f. exp(arcsin(x)-arctanh(x)).
 * https://oeis.org/A013430
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, changed
 * Formula:   a(n) = A006228(n+1) - n*A006228(n), where
 *            A006228(0)=A006228(1)=1, A006228(n) = (1+(n-2)^2)*A006228(n-2)
 * Range:     i8 n <= 6, i16 n <= 9, i32 n <= 13, i64 n <= 20, i128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A006228_a(idx_t n) {
    if (n == 0 || n == 1) return 1;
    seq_t result = 1;
    for (idx_t i = (n % 2 == 0) ? 2 : 3; i <= n; i += 2) {
        seq_t offset = (seq_t)(i - 2);
        seq_t mult = 1 + offset * offset;
        result = result * mult;
    }
    return result;
}

seq_t a(idx_t n) {
    return A006228_a(n + 1) - (seq_t)n * A006228_a(n);
}
