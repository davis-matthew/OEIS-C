/*
 * A194636  Least k >= 0 such that (2*n-1)*2^k - 1 or (2*n-1)*2^k + 1 is
 *          prime, or -1 if no such value exists.
 * https://oeis.org/A194636
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = least k >= 0 with (2n-1) 2^k - 1 or (2n-1) 2^k + 1 prime (unbounded; exact)
 * Range:     i8 n <= 1000, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

seq_t a(idx_t n)
{
    bn x = {0}, t = {0};
    bn_set_u64(&x, 2 * (uint64_t)n - 1);
    uint64_t k = 0;
    for (;; k++, bn_shl(&x, 1)) {                 /* x = (2n-1) 2^k */
        bn_copy(&t, &x); if (bn_cmp_u64(&t, 1) > 0) { bn_sub_u64(&t, 1); if (bn_isprime(&t)) break; }
        bn_copy(&t, &x); bn_add_u64(&t, 1);
        if (bn_isprime(&t)) break;
    }
    bn_free(&x); bn_free(&t);
    return (seq_t)k;
}
