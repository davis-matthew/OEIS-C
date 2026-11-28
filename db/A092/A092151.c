/*
 * A092151  A092673(n)*A092674(n).
 * https://oeis.org/A092151
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = c(n)*(phi(n) - c(n)), where c(n) = mu(n) - mu(n/2)
 *            (mu(n/2)=0 for odd n), i.e. A092673(n)*A092674(n) with
 *            A092674(n) = phi(n) - c(n)
 * Range:     i8 n <= 50, i16 n <= 50, i32 n <= 50, i64 n <= 50, i128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   mobius, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mobius.h"
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    seq_t c = mobius(n);
    if ((n & 1) == 0)
        c = c - mobius(n / 2);
    seq_t b = totient(n) - c;
    return c * b;
}
