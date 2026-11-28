/*
 * A194606  Least k >= 0 such that prime(n)*2^k - 1 or prime(n)*2^k + 1 is
 *          prime, or -1 if no such value exists, where prime(n) denotes the
 *          n-th prime number.
 * https://oeis.org/A194606
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = least k >= 0 with prime(n) 2^k - 1 or prime(n) 2^k + 1 prime (unbounded; exact)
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
    uint64_t p = 1, c = 0;
    while (c < (uint64_t)n) {
        p++;
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        c += pr;
    }
    bn x = {0}, t = {0};
    bn_set_u64(&x, p);
    uint64_t k = 0;
    for (;; k++, bn_shl(&x, 1)) {                 /* x = p 2^k */
        bn_copy(&t, &x); bn_sub_u64(&t, 1);
        if (bn_isprime(&t)) break;
        bn_copy(&t, &x); bn_add_u64(&t, 1);
        if (bn_isprime(&t)) break;
    }
    bn_free(&x); bn_free(&t);
    return (seq_t)k;
}
