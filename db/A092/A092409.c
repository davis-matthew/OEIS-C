/*
 * A092409  Erroneous version of A007921.
 * https://oeis.org/A092409
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th odd k such that k+2 is composite, with k = 89
 *            omitted (erroneous A007921); computed by search
 * Range:     i8 n <= 24, i16 n <= 24, i32 n <= 24, i64 n <= 24, i128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n) {
    idx_t count = 0;
    uint64_t k = 1;
    for (;;) {
        if (k != 89 && !is_prime_u64(k + 2)) {
            count++;
            if (count == n) break;
        }
        k += 2;
    }
    return (seq_t)k;
}
