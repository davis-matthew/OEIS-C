/*
 * A099639  Duplicate of A003555.
 * https://oeis.org/A099639
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = R*(R+1)/2 where R = (10^n - 1)/9 (repunit); duplicate of
 *            A003555
 * Range:     i8 n <= 2, i16 n <= 3, i32 n <= 5, i64 n <= 8, i128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A003555_a(idx_t n) {
    seq_t r = 0;
    idx_t i;
    for (i = 0; i < n; i++)
        r = r * 10 + 1;
    return r * ((r + 1) / 2);
}

seq_t a(idx_t n) {
    return A003555_a(n);
}
