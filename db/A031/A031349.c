/*
 * A031349  3-multiplicative persistence: number of iterations of "multiply
 *          3rd powers of digits" needed to reach 0 or 1.
 * https://oeis.org/A031349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   number of steps x -> Prod (digit of x)^3 to reach 0 or 1 (exact products)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    bn x = {0};
    bn_set_u64(&x, (uint64_t)n);
    uint64_t c = 0;
    while (bn_cmp_u64(&x, 1) > 0) {
        unsigned char *d;
        int k = bn_decimal(&x, &d);
        bn_set_u64(&x, 1);
        for (int i = 0; i < k; i++) bn_mul_u32(&x, (uint32_t)d[i] * d[i] * d[i]);
        free(d);
        c++;
    }
    bn_free(&x);
    return (seq_t)c;
}
