/*
 * A057217  a(n) = smallest positive integer k such that 1 + n*k! is a prime.
 * https://oeis.org/A057217
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with n*k! + 1 prime (unbounded search, exact values)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

seq_t a(idx_t n)
{
    bn v = {0}, c = {0};
    bn_set_u64(&v, (uint64_t)n);
    for (uint64_t k = 1;; k++) {
        bn_mul_u64(&v, k);
        bn_copy(&c, &v);
        bn_add_u64(&c, 1);
        if (bn_isprime(&c)) { bn_free(&v); bn_free(&c); return (seq_t)k; }
    }
}
