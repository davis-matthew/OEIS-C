/*
 * A257971  First differences of A006921.
 * https://oeis.org/A257971
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A006921(n+1) - A006921(n), where A006921(n) =
 *            Sum_{r=0..floor(n/2)} (binomial(n-r,r) mod 2) * 2^(floor(n/2)-r)
 * Range:     i8 n <= 12, i16 n <= 28, i32 n <= 60, i64 n <= 124,
 *            i128 n <= 252, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/pow2.h"

static seq_t A006921_a(idx_t n) {
    seq_t result = 0;
    idx_t half_n = n / 2;

    for (idx_t r = 0; r <= half_n; r++) {
        idx_t n_minus_r = n - r;
        if ((n_minus_r & r) == r) {
            result = result + pow2(half_n - r);
        }
    }

    return result;
}

seq_t a(idx_t n) {
    return A006921_a(n + 1) - A006921_a(n);
}
