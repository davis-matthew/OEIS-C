/*
 * A055515  a(n) = (2^n - 1)/product(2^p - 1) where the product is over all
 *          distinct primes p that divide n.
 * https://oeis.org/A055515
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (2^n - 1) / Prod_{p | n} (2^p - 1) (exact)
 * Range:     u8 n <= 15, u16 n <= 23, u32 n <= 39, u64 n <= 71, u128 n <= 143,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    bn num = {0}, den = {0}, t = {0}, q = {0};
    bn_pow_u64(&num, 2, m); bn_sub_u64(&num, 1);
    bn_set_u64(&den, 1);
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        while (m % p == 0) m /= p;
        bn_pow_u64(&t, 2, p); bn_sub_u64(&t, 1);
        bn_mul(&den, &den, &t);
    }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&t); bn_free(&q);
    return v;
}
