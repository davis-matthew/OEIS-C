/*
 * A283020  For p = prime(n), number of iterations of the function f(x) =
 *          2*x^3-1 that leave p prime.
 * https://oeis.org/A283020
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   p = prime(n); count the iterations p -> 2p^3 - 1 that stay prime (exact values)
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
    uint64_t p = 1, c = 0;
    while (c < (uint64_t)n) {
        p++;
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        c += pr;
    }
    bn x = {0}, t = {0};
    bn_set_u64(&x, p);
    uint64_t i = 0;
    for (;;) {
        bn_mul(&t, &x, &x); bn_mul(&t, &t, &x); bn_add(&t, &t, &t); bn_sub_u64(&t, 1);
        if (!bn_isprime(&t)) break;
        bn_copy(&x, &t); i++;
    }
    bn_free(&x); bn_free(&t);
    return (seq_t)i;
}
