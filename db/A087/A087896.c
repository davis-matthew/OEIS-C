/*
 * A087896  Least prime p such that n^p - (n-1)^p is composite.
 * https://oeis.org/A087896
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least prime p with n^p - (n-1)^p composite (exact values)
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
    uint64_t N = (uint64_t)n;
    bn x = {0}, y = {0};
    for (uint64_t p = 2;; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        bn_pow_u64(&x, N, p); bn_pow_u64(&y, N - 1, p);
        bn_sub(&x, &x, &y);
        if (!bn_isprime(&x)) { bn_free(&x); bn_free(&y); return (seq_t)p; }
    }
}
