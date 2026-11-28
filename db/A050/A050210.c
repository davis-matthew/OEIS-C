/*
 * A050210  Largest denominator in unit fraction representation of triangle of
 *          numbers 1/2, 1/3, 2/3, 1/4, 2/4, ... as computed with greedy
 *          algorithm.
 * https://oeis.org/A050210
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabl, easy, changed
 * Formula:   greedy Egyptian fraction of k/r (row r, k = 1..r-1); a = its last
 *            (largest) denominator, computed exactly
 * Range:     u8 n <= 53, u16 n <= 124, u32 n <= 440, u64 n <= 1370,
 *            u128 n <= 1370, big any n
 * Validated: full, pass, 10011 terms through n = 10012 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n - 2, r = 2;
    while (r * (r - 1) / 2 <= m) r++;
    uint64_t k = (uint64_t)n - 1 - (r - 1) * (r - 2) / 2;
    bn A = {0}, B = {0}, d = {0}, t = {0}, g = {0}, q = {0};
    bn_set_u64(&A, k); bn_set_u64(&B, r);
    bn_gcd(&g, &A, &B);
    bn_divmod(&q, NULL, &A, &g); bn_copy(&A, &q);
    bn_divmod(&q, NULL, &B, &g); bn_copy(&B, &q);
    for (;;) {
        bn_add(&t, &B, &A); bn_sub_u64(&t, 1);
        bn_divmod(&d, NULL, &t, &A);            /* d = ceil(B/A) */
        bn_mul(&t, &A, &d); bn_sub(&t, &t, &B); /* A' = A d - B */
        if (bn_is_zero(&t)) break;
        bn_mul(&B, &B, &d);                     /* B' = B d */
        bn_gcd(&g, &t, &B);
        bn_divmod(&A, NULL, &t, &g);
        bn_divmod(&q, NULL, &B, &g); bn_copy(&B, &q);
    }
    seq_t v = bn_to_seq(&d);
    bn_free(&A); bn_free(&B); bn_free(&d); bn_free(&t); bn_free(&g); bn_free(&q);
    return v;
}
