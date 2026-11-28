/*
 * A245714  Least number k > 0 such that n + k! is prime, or 0 if no such k
 *          exists.
 * https://oeis.org/A245714
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   least k > 0 with n + k! prime; k < n suffices (n | k! for k >= n > 1), else 0
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-25)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn f = {0}, t = {0};
    bn_set_u64(&f, 1);
    for (uint64_t k = 1; k < N || (N <= 1 && k <= 2); k++) {
        bn_mul_u64(&f, k);
        bn_copy(&t, &f); bn_add_u64(&t, N);
        if (bn_isprime(&t)) { bn_free(&f); bn_free(&t); return (seq_t)k; }
    }
    bn_free(&f); bn_free(&t);
    return 0;
}
