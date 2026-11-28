/*
 * A215236  Greatest integer k such that n^i has no identical consecutive
 *          digits for i = 0..k.
 * https://oeis.org/A215236
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A217157(n) - 1, A217157(n) = least k >= 1 with two equal adjacent digits in n^k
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

/* least k >= 1 with two equal adjacent decimal digits in n^k (exact powers);
   *dg = that first repeated digit (from the left) */
static uint64_t first_k(uint64_t n, int *dg)
{
    bn p = {0};
    bn_set_u64(&p, 1);
    for (uint64_t k = 1;; k++) {
        bn_mul_u64(&p, n);
        unsigned char *d;
        int c = bn_decimal(&p, &d);
        for (int i = c - 1; i > 0; i--)            /* most significant first */
            if (d[i] == d[i - 1]) { *dg = d[i]; free(d); bn_free(&p); return k; }
        free(d);
    }
}

seq_t a(idx_t n)
{
    int dg;
    return (seq_t)(first_k((uint64_t)n, &dg) - 1);
}
