/*
 * A083075  Square array read by antidiagonals: T(n,k) = (k*(2*k+3)^n +
 *          1)/(k+1).
 * https://oeis.org/A083075
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = (k (2k+3)^n + 1)/(k+1); antidiagonal s lists T(t, s-t), t = 0..s (exact)
 * Range:     u8 n <= 18, u16 n <= 41, u32 n <= 113, u64 n <= 291,
 *            u128 n <= 806, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t t = N - s * (s + 1) / 2, k = s - t;
    bn x = {0}, d = {0}, q = {0};
    bn_pow_u64(&x, 2 * k + 3, t);
    bn_mul_u64(&x, k);
    bn_add_u64(&x, 1);
    bn_set_u64(&d, k + 1);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
