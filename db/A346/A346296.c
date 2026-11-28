/*
 * A346296  a(0) = 1; thereafter a(n) = 2*a(n-1) + 1, with digits rearranged
 *          into nondecreasing order.
 * https://oeis.org/A346296
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(0) = 1; a(n) = digits of 2a(n-1) + 1 sorted into nondecreasing order (exact)
 * Range:     u8 n <= 8, u16 n <= 22, u32 n <= 53, u64 n <= 107, u128 n <= 224,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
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
        bn_add(&x, &x, &x); bn_add_u64(&x, 1);
        unsigned char *d;
        int k = bn_decimal(&x, &d), cnt[10] = {0};
        for (int i = 0; i < k; i++) cnt[d[i]]++;
        free(d);
        bn_set_u64(&x, 0);
        for (int g = 1; g <= 9; g++)                  /* zeros sort first and vanish as leading digits */
            for (int c = 0; c < cnt[g]; c++) { bn_mul_u32(&x, 10); bn_add_u64(&x, (uint64_t)g); }
        at++;
    }
    return bn_to_seq(&x);
}
