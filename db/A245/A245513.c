/*
 * A245513  Smallest m such that neither of the two odd numbers that bracket
 *          n^m is a prime.
 * https://oeis.org/A245513
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   least m >= 1 with n^m - d and n^m + d both nonprime, d = 1 for even n, 2 for odd n
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, d = (N & 1) ? 2 : 1;
    bn p = {0}, t = {0};
    bn_set_u64(&p, 1);
    for (uint64_t m = 1;; m++) {
        bn_mul_u64(&p, N);
        int pr = 0;
        if (bn_cmp_u64(&p, d) > 0) { bn_copy(&t, &p); bn_sub_u64(&t, d); pr |= bn_isprime(&t); }
        bn_copy(&t, &p); bn_add_u64(&t, d); pr |= bn_isprime(&t);
        if (!pr) { bn_free(&p); bn_free(&t); return (seq_t)m; }
    }
}
