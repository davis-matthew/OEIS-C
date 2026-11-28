/*
 * A155052  Image of symmetric Catalan based triangle A155050 under
 *          ((1+x)/(1-x),x)^{-1}.
 * https://oeis.org/A155052
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(i,k) = Sum_{j=k..i} c(i-j) * A155050(j,k), with c(0) = 1 and
 *            c(m) = 2*(-1)^m for m >= 1 (coefficients of (1-x)/(1+x)),
 *            A155050(j,k) = Catalan(min(k, j-k)); a(n) = T(i,k), n =
 *            i*(i+1)/2 + k
 * Range:     i8 n <= 65, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   catalan
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/catalan.h"

seq_t a(idx_t n)
{
    idx_t i = 0;
    while ((i + 1) * (i + 2) / 2 <= n) i++;
    idx_t k = n - i * (i + 1) / 2;
    seq_t s = 0;
    for (idx_t j = k; j <= i; j++) {
        idx_t r = j - k;
        idx_t m = (r < k) ? r : k;          /* min(k, j-k) */
        seq_t t = catalan(m);
        idx_t d = i - j;
        if (d == 0) s += t;
        else if (d & 1) s -= 2 * t;
        else s += 2 * t;
    }
    return s;
}
