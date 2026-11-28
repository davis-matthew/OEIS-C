/*
 * A174883  Largest odd divisors of Fibonacci numbers.
 * https://oeis.org/A174883
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = odd part of Fibonacci(n) (exact)
 * Range:     u8 n <= 13, u16 n <= 24, u32 n <= 48, u64 n <= 93, u128 n <= 186,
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
    bn f0 = {0}, f1 = {0};
    bn_set_u64(&f0, 0); bn_set_u64(&f1, 1);
    for (uint64_t i = 0; i < (uint64_t)n; i++) { bn_add(&f0, &f0, &f1); bn t = f0; f0 = f1; f1 = t; }
    if (!bn_is_zero(&f0)) bn_shr(&f0, bn_ctz(&f0));
    seq_t v = bn_to_seq(&f0);
    bn_free(&f0); bn_free(&f1);
    return v;
}
