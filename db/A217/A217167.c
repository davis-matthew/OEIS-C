/*
 * A217167  a(n) is the first digit (from the left) to appear two times in
 *          succession in the decimal representation of n^A217157(n).
 * https://oeis.org/A217167
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, base
 * Formula:   first digit (from the left) occurring twice in succession in n^A217157(n)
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
    first_k((uint64_t)n, &dg);
    return (seq_t)dg;
}
