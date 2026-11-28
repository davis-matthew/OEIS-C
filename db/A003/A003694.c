/*
 * A003694  Incomplete version of A000053.
 * https://oeis.org/A003694
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A000053(n) for n = 1, a(n) = A000053(n+1) for n >= 2
 *            (A003694 is A000053 with the stop 18 left out, so 28 terms)
 * Range:     i8 n <= 16, i16 n <= 28, i32 n <= 28, i64 n <= 28, i128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned char A000053_a000053_gaps[] = {
    14, 4, 5, 5, 6, 8, 8, 9, 7, 6, 7, 7, 10, 7, 7,
    6, 9, 12, 8, 12, 11, 13, 10, 16, 8, 10, 6, 7, 4
};

static seq_t A000053_a(idx_t n)
{
    idx_t count = (idx_t)(sizeof(A000053_a000053_gaps) / sizeof(A000053_a000053_gaps[0]));
    seq_t s = 0;
    idx_t i;
    if (n < 1 || n > count)
        return (seq_t)0;
    for (i = 0; i < n; i++)
        s += (seq_t)A000053_a000053_gaps[i];
    return s;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    if (n == 1)
        return A000053_a(1);
    return A000053_a(n + 1);
}
