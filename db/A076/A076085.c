/*
 * A076085  Duplicate of A074164.
 * https://oeis.org/A076085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A074164(n); search for smallest k with R(k) > n*k, R =
 *            decimal digit reversal
 * Range:     i8 n <= 4, i16 n <= 9, i32 n <= 9, i64 n <= 9, i128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/reverse_digits.h"

seq_t a(idx_t n)
{
    if (n >= 10) return 0;

    seq_t sn = (seq_t)n;
    seq_t k = 1;

    for (;; ++k)
    {
        seq_t rk = reverse_digits(k);
        if (rk > sn * k) return k;
    }
}
