/*
 * A362090  a(n) = A328749(A362089(n)).
 * https://oeis.org/A362090
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = A328749(A362089(n)); a nonzero base-3 digit d of n at
 *            position k moves to position k + (number of nonzero digits below
 *            k) and contributes (-1)^d * 2^position
 * Range:     i8 n <= 93, i16 n <= 6561, i32 n <= 6561, i64 n <= 6561,
 *            i128 n <= 6561, big any n
 * Validated: full, pass, 6562 terms through n = 6561 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"

seq_t a(idx_t n) {
    seq_t res = 0;
    idx_t m = n;
    idx_t j = 0;
    while (m != 0) {
        idx_t d = m % 3;
        m /= 3;
        if (d == 1) {
            res -= pow2(j);
            j += 2;
        } else if (d == 2) {
            res += pow2(j);
            j += 2;
        } else {
            j += 1;
        }
    }
    return res;
}
