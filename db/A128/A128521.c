/*
 * A128521  A128174 * A054525 * A000012.
 * https://oeis.org/A128521
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T = A128174 * A054525 * A000012 (lower triangular matrices), so
 *            T(r,c) = Sum_{m=c..r, m==r mod 2} Sum_{i=c..m, i|m} mu(m/i);
 *            a(n) reads T by rows
 * Range:     i8 n <= 55, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mobius
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mobius.h"

seq_t a(idx_t n) {
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t c = n - r * (r - 1) / 2;
    seq_t sum = 0;
    for (idx_t m = c; m <= r; ++m) {
        if (((r - m) & 1) != 0) continue;
        for (idx_t i = c; i <= m; ++i) {
            if (m % i == 0) sum += mobius(m / i);
        }
    }
    return sum;
}
