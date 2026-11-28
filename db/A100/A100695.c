/*
 * A100695  Largest denominator used in the Egyptian fraction representation
 *          of n/(n + 1) by the greedy algorithm.
 * https://oeis.org/A100695
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   greedy Egyptian fraction of n/(n+1); a(n) = its last (largest) denominator (exact)
 * Range:     u8 n <= 15, u16 n <= 29, u32 n <= 69, u64 n <= 209,
 *            u128 n <= 209, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    bn A = {0}, B = {0}, d = {0}, t = {0}, g = {0}, q = {0};
    bn_set_u64(&A, (uint64_t)n); bn_set_u64(&B, (uint64_t)n + 1);
    for (;;) {
        bn_add(&t, &B, &A); bn_sub_u64(&t, 1);
        bn_divmod(&d, NULL, &t, &A);            /* d = ceil(B/A) */
        bn_mul(&t, &A, &d); bn_sub(&t, &t, &B);
        if (bn_is_zero(&t)) break;
        bn_mul(&B, &B, &d);
        bn_gcd(&g, &t, &B);
        bn_divmod(&A, NULL, &t, &g);
        bn_divmod(&q, NULL, &B, &g); bn_copy(&B, &q);
    }
    seq_t v = bn_to_seq(&d);
    bn_free(&A); bn_free(&B); bn_free(&d); bn_free(&t); bn_free(&g); bn_free(&q);
    return v;
}
