/*
 * A005781  Erroneous version of A273867.
 * https://oeis.org/A005781
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A273867(n) - [n mod 21 == 6]; the periodic degree list of
 *            W(E_6), W(E_7), W(E_8) with the 6th term 11 instead of 12
 * Range:     i8 n <= 6, i16 n <= 6, i32 n <= 6, i64 n <= 6, i128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A273867_a(idx_t n)
{
    static const seq_t pattern[21] = {
        2, 5, 6, 8, 9, 12,
        2, 6, 8,10,12,14,18,
        2, 8,12,14,18,20,24,30
    };
    return pattern[(n - 1) % 21];
}

seq_t a(idx_t n)
{
    seq_t v = A273867_a(n);
    if ((n - 1) % 21 == 5) v -= 1;
    return v;
}
