/*
 * A301278  Numerator of variance of n-th row of Pascal's triangle.
 * https://oeis.org/A301278
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(0) = 0; a(n) = numerator of C(2n,n)/n - 4^n/(n(n+1)) (exact)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 16, u64 n <= 31, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 1660 terms through n = 1659 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 0;
    br x = {{0}, {0}, 0}, y = {{0}, {0}, 0};
    br_set_i64(&x, 1, N);
    for (uint64_t i = 1; i <= N; i++) { bn_mul_u64(&x.num, N + i); bn_divmod_u32(&x.num, (uint32_t)i); }   /* C(2n,n) */
    br_norm(&x);
    br_set_i64(&y, 1, N * (N + 1));
    bn_pow_u64(&y.num, 4, N);
    br_norm(&y);
    br_sub(&x, &x, &y);
    seq_t v = br_num_seq(&x);
    br_free(&x); br_free(&y);
    return v;
}
