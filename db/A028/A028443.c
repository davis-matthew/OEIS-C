/*
 * A028443  Erroneous version of A001108.
 * https://oeis.org/A028443
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A001108(n+1) for n != 4, where A001108(m) =
 *            6*A001108(m-1) - A001108(m-2) + 2, A001108(0)=0, A001108(1)=1;
 *            the erroneous term is a(4) = 841
 * Range:     i8 n <= 2, i16 n <= 5, i32 n <= 5, i64 n <= 5, i128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A001108_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;

    seq_t a_prev2 = 0;
    seq_t a_prev1 = 1;

    for (idx_t i = 2; i <= n; i++) {
        seq_t a_curr = 6 * a_prev1 - a_prev2 + 2;
        a_prev2 = a_prev1;
        a_prev1 = a_curr;
    }

    return a_prev1;
}

seq_t a(idx_t n) {
    if (n == 4) return 841;
    return A001108_a(n + 1);
}
