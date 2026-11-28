/*
 * A226167  Array read by antidiagonals: a(i,j) is the number of ways of
 *          labeling a tableau of shape (i,1^j) with the integers 1, 2, ...
 *          i+j-2 (each label being used once) such that the first row is
 *          decreasing, and the first column has m-1 labels.
 * https://oeis.org/A226167
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(i,j) = (i+j-2)!/i! (2i+j-1) j/2; antidiagonal d = i+j lists i = 1..d-1 (exact)
 * Range:     u8 n <= 10, u16 n <= 28, u32 n <= 78, u64 n <= 190,
 *            u128 n <= 561, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 2, cum = 0;
    while (cum + d - 1 < N) { cum += d - 1; d++; }
    uint64_t i = N - cum, j = d - i;
    bn x = {0}, f = {0}, q = {0};
    bn_set_u64(&x, 1);
    for (uint64_t t = 2; t <= i + j - 2; t++) bn_mul_u64(&x, t);
    bn_mul_u64(&x, (2 * i + j - 1) * j);
    bn_set_u64(&f, 2);
    for (uint64_t t = 2; t <= i; t++) bn_mul_u64(&f, t);
    bn_divmod(&q, NULL, &x, &f);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&f); bn_free(&q);
    return v;
}
