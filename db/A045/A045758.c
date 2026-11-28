/*
 * A045758  Duplicate of A035474.
 * https://oeis.org/A045758
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = Sum_{k=1}^{10} 2^k*C(10,k)*C(n-1,k-1) + 2^10*C(n+4,9),
 *            a(0) = 1
 * Range:     i8 n <= 1, i16 n <= 5, i32 n <= 10, i64 n <= 10, i128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 10 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;

    static const seq_t factor[11] = {
        1, 20, 180, 960, 3360, 8064, 13440, 15360, 11520, 5120, 1024
    };

    seq_t result = 0;

    for (idx_t k = 1; k <= 10; ++k) {
        if (k - 1 > n - 1) break;
        result += factor[k] * binomial(n - 1, k - 1);
    }

    if (n + 4 >= 9) {
        result += factor[10] * binomial(n + 4, 9);
    }

    return result;
}
