/*
 * A127468  Triangle read by rows: matrix product A127466*A054525.
 * https://oeis.org/A127468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = n * Sum_{j=k..n, k|j, j|n} phi(j)*mu(j/k); a(n) =
 *            T(r,k) read by rows (A127466*A054525)
 * Range:     i8 n <= 78, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mobius, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient.h"
#include "../utils/mobius.h"

seq_t a(idx_t n) {
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) ++r;
    idx_t k = n - (r * (r - 1)) / 2;
    seq_t s = 0;
    for (idx_t j = k; j <= r; j += k) {
        if (r % j != 0) continue;
        s += totient(j) * mobius(j / k);
    }
    return (seq_t)r * s;
}
