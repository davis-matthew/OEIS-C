/*
 * A289078  Number of orderless same-trees of weight n.
 * https://oeis.org/A289078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(n) = 1 + Sum_{d|n, d>1} C(a(n/d) + d - 1, d) (exact, cached)
 * Range:     u8 n <= 15, u16 n <= 31, u32 n <= 71, u64 n <= 143,
 *            u128 n <= 287, big any n
 * Validated: full, pass, 2500 terms through n = 2500 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static bn *A = NULL;
static uint64_t cap = 0;

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N >= cap) {
        uint64_t nc = cap ? 2 * cap : 256;
        while (nc <= N) nc *= 2;
        A = (bn *)realloc(A, nc * sizeof(bn));
        for (uint64_t i = cap; i < nc; i++) { bn z = {0}; A[i] = z; }
        for (uint64_t m = cap ? cap : 1; m < nc; m++) {
            if (m == 1) { bn_set_u64(&A[1], 1); continue; }
            bn s = {0}, c = {0}, t = {0};
            bn_set_u64(&s, 1);
            for (uint64_t d = 2; d <= m; d++) {
                if (m % d) continue;
                bn_set_u64(&c, 1);                     /* C(A(m/d) + d - 1, d), stepwise exact */
                for (uint64_t i = 1; i <= d; i++) {
                    bn_copy(&t, &A[m / d]); bn_add_u64(&t, i - 1);
                    bn_mul(&c, &c, &t); bn_divmod_u32(&c, (uint32_t)i);
                }
                bn_add(&s, &s, &c);
            }
            bn_copy(&A[m], &s);
            bn_free(&s); bn_free(&c); bn_free(&t);
        }
        cap = nc;
    }
    return bn_to_seq(&A[N]);
}
