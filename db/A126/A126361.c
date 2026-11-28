/*
 * A126361  Duplicate of A002714.
 * https://oeis.org/A126361
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(0) = 1; a(n) = number of length-n words over {1..7} with
 *            adjacent letters differing by at most 1; c_j(1) = 1, c_j(m) =
 *            c_{j-1}(m-1) + c_j(m-1) + c_{j+1}(m-1), a(n) = Sum_j c_j(n)
 *            (duplicate of A002714)
 * Range:     i8 n <= 3, i16 n <= 9, i32 n <= 19, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

static seq_t A002714_a(idx_t n) {
    seq_t c[7], d[7];
    seq_t s;
    idx_t i;
    int j;

    if (n == 0) return (seq_t)1;

    for (j = 0; j < 7; j++) c[j] = (seq_t)1;

    for (i = 1; i < n; i++) {
        for (j = 0; j < 7; j++) {
            seq_t t = c[j];
            if (j > 0) t += c[j - 1];
            if (j < 6) t += c[j + 1];
            d[j] = t;
        }
        for (j = 0; j < 7; j++) c[j] = d[j];
    }

    s = (seq_t)0;
    for (j = 0; j < 7; j++) s += c[j];
    return s;
}

seq_t a(idx_t n) {
    return A002714_a(n);
}
