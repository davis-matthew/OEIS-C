/*
 * A181757  Erroneous version of A181753.
 * https://oeis.org/A181757
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = ((B[(n-1)%7] - 1 + 5*(((n-1)/7)%8)) % 8) + 1 with B =
 *            [1,3,5,6,7,2,5] (A181753, period 56), except that a(49) = 2 (the
 *            erroneous value)
 * Range:     i8 n <= 56, i16 n <= 56, i32 n <= 56, i64 n <= 56, i128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A181757_base(idx_t n) {
    idx_t pos   = (n - 1) % 7;
    idx_t block = ((n - 1) / 7) % 8;
    static const seq_t B[7] = {1, 3, 5, 6, 7, 2, 5};
    seq_t shift = (seq_t)((5 * block) % 8);
    seq_t val = B[pos];
    return (((val - 1) + shift) % 8) + 1;
}

seq_t a(idx_t n) {
    if (n == 49) return (seq_t)2;
    return A181757_base(n);
}
