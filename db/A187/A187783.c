/*
 * A187783  De Bruijn's triangle, T(m,n) = (m*n)!/(n!^m) read by downward
 *          antidiagonals.
 * https://oeis.org/A187783
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(m,n) = (mn)!/(n!)^m; antidiagonal s lists T(i, s-1-i), i = 0..s-1 (exact)
 * Range:     u8 n <= 23, u16 n <= 31, u32 n <= 48, u64 n <= 71, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 1485 terms through n = 1484 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 1;
    while (s * (s + 1) / 2 <= N) s++;
    uint64_t i = N - s * (s - 1) / 2, m = i, nn = s - 1 - i;   /* T(m, nn) */
    bn x = {0}, f = {0}, q = {0};
    bn_set_u64(&x, 1);
    for (uint64_t t = 2; t <= m * nn; t++) bn_mul_u64(&x, t);
    bn_set_u64(&f, 1);
    for (uint64_t r = 0; r < m; r++) for (uint64_t t = 2; t <= nn; t++) bn_mul_u64(&f, t);
    bn_divmod(&q, NULL, &x, &f);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&f); bn_free(&q);
    return v;
}
