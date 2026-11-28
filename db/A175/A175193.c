/*
 * A175193  a(n) is the smallest positive integer such that (the n-th
 *          prime)+a(n)! is prime, or -1 if no such prime exists.
 * https://oeis.org/A175193
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with prime(n) + k! prime (unbounded search; exact values)
 * Range:     u8 n <= 7384, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    uint64_t p = 1, c = 0;
    while (c < (uint64_t)n) {
        p++;
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        c += pr;
    }
    bn f = {0}, t = {0};
    bn_set_u64(&f, 1);
    for (uint64_t k = 1;; k++) {
        bn_mul_u64(&f, k);
        bn_copy(&t, &f); bn_add_u64(&t, p);
        if (bn_isprime(&t)) { bn_free(&f); bn_free(&t); return (seq_t)k; }
    }
}
