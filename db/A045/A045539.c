/*
 * A045539  Multiply by 5 and reverse.
 * https://oeis.org/A045539
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(0) = 1, a(i+1) = reversal of the decimal digits of 5*a(i) (exact)
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 37, u64 n <= 77, u128 n <= 168,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0};
    static uint64_t at = 0;
    static int started = 0;
    if (!started || (uint64_t)n < at) { bn_set_u64(&x, 1); at = 0; started = 1; }
    while (at < (uint64_t)n) {
        bn_mul_u32(&x, 5);
        unsigned char *d;
        int k = bn_decimal(&x, &d);
        bn_set_u64(&x, 0);
        for (int i = 0; i < k; i++) { bn_mul_u32(&x, 10); bn_add_u64(&x, d[i]); }
        free(d);
        at++;
    }
    return bn_to_seq(&x);
}
