/*
 * A217177  a(n) is the number of digits in the decimal representation of the
 *          smallest power of n that contains two consecutive identical
 *          digits.
 * https://oeis.org/A217177
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, base
 * Formula:   number of decimal digits of n^k for the least k >= 1 with two equal adjacent digits
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    bn p = {0};
    bn_set_u64(&p, 1);
    for (;;) {
        bn_mul_u64(&p, (uint64_t)n);
        unsigned char *d;
        int c = bn_decimal(&p, &d), hit = 0;
        for (int i = c - 1; i > 0 && !hit; i--) if (d[i] == d[i - 1]) hit = 1;
        free(d);
        if (hit) { bn_free(&p); return (seq_t)c; }
    }
}
