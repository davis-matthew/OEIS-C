/*
 * A318291  a(n) is the minimum k > 0 such that n*2^k - 3 is prime, or 0 if no
 *          such k exists.
 * https://oeis.org/A318291
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   least k > 0 with n 2^k - 3 prime; 0 when 3 | n and n > 3 (then 3 divides every term)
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
    if (N % 3 == 0 && N > 3) return 0;
    bn x = {0}, t = {0};
    bn_set_u64(&x, N);
    for (uint64_t k = 1;; k++) {
        bn_shl(&x, 1);
        bn_copy(&t, &x); bn_sub_u64(&t, 3);
        if (bn_isprime(&t)) { bn_free(&x); bn_free(&t); return (seq_t)k; }
    }
}
