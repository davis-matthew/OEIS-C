/*
 * A131331  A046854 * A000012(signed).
 * https://oeis.org/A131331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = Sum_{j=k..n} (-1)^(j-k) * A046854(n,j), where
 *            A046854(n,j) = binomial(floor((n+j)/2), j); a(n) is T read by
 *            rows
 * Range:     i8 n <= 54, i16 n <= 54, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t c = n - r * (r + 1) / 2;
    seq_t s = 0;
    for (idx_t j = c; j <= r; ++j) {
        seq_t t = binomial((r + j) / 2, j);
        if (((j - c) & 1U) == 0U) s += t;
        else s -= t;
    }
    return s;
}
