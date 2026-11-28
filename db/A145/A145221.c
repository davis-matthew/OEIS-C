/*
 * A145221  Duplicate of A000387.
 * https://oeis.org/A145221
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n*a(n-1) + (-1)^n*n*(n-1)/2, a(0) = 0 (duplicate of
 *            A000387)
 * Range:     i8 n <= 5, i16 n <= 8, i32 n <= 13, i64 n <= 20, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A000387_a(idx_t n) {
    if (n <= 1) return 0;

    seq_t result = 0;

    for (idx_t i = 1; i <= n; i++) {
        seq_t si = (seq_t)i;
        seq_t new_result = si * result;

        seq_t term = si * (si - 1) / 2;
        if (i % 2 == 0) {
            new_result = new_result + term;
        } else {
            new_result = new_result - term;
        }

        result = new_result;
    }

    return result;
}

seq_t a(idx_t n) {
    return A000387_a(n);
}
