/*
 * A259467  Erroneous version of A003092.
 * https://oeis.org/A259467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A003092(n+1) = (n+1)*n^2*(5n-5)!/(4n-2)! for n != 7; a(7)
 *            = 157826240, the erroneous term in the OEIS data (the true
 *            A003092(8) is 257826240)
 * Range:     i8 n <= 3, i16 n <= 4, i32 n <= 7, i64 n <= 7, i128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A003092_a(idx_t n) {
    if (n == 1) return 0;
    seq_t result = (seq_t)n;
    result *= ((seq_t)(n - 1) * (seq_t)(n - 1));
    if (n >= 4) {
        for (idx_t i = 4 * n - 5; i <= 5 * n - 10; i++) {
            result *= (seq_t)i;
        }
    } else {
        for (idx_t i = 5 * n - 9; i <= 4 * n - 6; i++) {
            result /= (seq_t)i;
        }
    }
    return result;
}

seq_t a(idx_t n) {
    if (n == 7) return (seq_t)157826240;
    return A003092_a(n + 1);
}
