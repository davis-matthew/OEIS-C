/*
 * A249544  Array read by antidiagonals: T(m,n) read in binary is a palindrome
 *          with m runs of n ones separated by single zeros.
 * https://oeis.org/A249544
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(m,n) = (2^((n+1)m) - 1)(2^n - 1)/(2^(n+1) - 1); antidiagonal d lists m = 1..d,
 *            n = d+1-m (exact)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 49, u64 n <= 110,
 *            u128 n <= 219, big any n
 * Validated: full, pass, 6441 terms through n = 6441 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t m = N - d * (d - 1) / 2, n = d + 1 - m;
    bn x = {0}, y = {0}, z = {0}, q = {0};
    bn_pow_u64(&x, 2, (n + 1) * m); bn_sub_u64(&x, 1);
    bn_pow_u64(&y, 2, n); bn_sub_u64(&y, 1);
    bn_mul(&x, &x, &y);
    bn_pow_u64(&z, 2, n + 1); bn_sub_u64(&z, 1);
    bn_divmod(&q, NULL, &x, &z);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&y); bn_free(&z); bn_free(&q);
    return v;
}
