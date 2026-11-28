/*
 * A096606  a(n) = A002264(n-1) - A096605(n).
 * https://oeis.org/A096606
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A002264(n-1) - A096605(n), with A002264(n) = floor(n/3),
 *            A096605(1) = 1, A096605(n) = floor((floor(n/2) +
 *            A096605(floor(n/2)))/2)
 * Range:     i8 n <= 99, i16 n <= 99, i32 n <= 99, i64 n <= 99, i128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002264_a(idx_t n)
{
    return (seq_t)(n / 3);
}

static seq_t A096605_a(idx_t n)
{
    if (n <= 1)
        return 1;
    idx_t m = n >> 1;
    seq_t am = A096605_a(m);
    return ((seq_t)m + am) / 2;
}

seq_t a(idx_t n)
{
    return A002264_a(n - 1) - A096605_a(n);
}
