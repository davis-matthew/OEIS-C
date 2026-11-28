/*
 * A231631  Least positive integer k < n with k!*(n-k) + 1 prime, or 0 if such
 *          an integer k does not exist.
 * https://oeis.org/A231631
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k in 1..n-1 with k! (n-k) + 1 prime, 0 if none (exact values)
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
    uint64_t N = (uint64_t)n;
    bn f = {0}, t = {0};
    bn_set_u64(&f, 1);
    for (uint64_t k = 1; k < N; k++) {
        bn_mul_u64(&f, k);
        bn_copy(&t, &f); bn_mul_u64(&t, N - k); bn_add_u64(&t, 1);
        if (bn_isprime(&t)) { bn_free(&f); bn_free(&t); return (seq_t)k; }
    }
    bn_free(&f); bn_free(&t);
    return 0;
}
