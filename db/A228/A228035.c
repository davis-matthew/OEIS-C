/*
 * A228035  Triangle T(n,k), read by rows: T(n,k) is the denominator of
 *          (1-2^(n-k+1))/(1-2^(k+1)).
 * https://oeis.org/A228035
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, frac
 * Formula:   T(n,k) = denominator of (1 - 2^(n-k+1))/(1 - 2^(k+1)) (exact)
 * Range:     u8 n <= 43, u16 n <= 151, u32 n <= 559, u64 n <= 2143,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* denominator of (1 - 2^(n-k+1))/(1 - 2^(k+1)) = (2^(k+1) - 1)/gcd(2^(k+1) - 1, 2^(n-k+1) - 1) */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    bn d = {0}, m = {0}, g = {0}, q = {0};
    bn_pow_u64(&d, 2, k + 1); bn_sub_u64(&d, 1);
    bn_pow_u64(&m, 2, n - k + 1); bn_sub_u64(&m, 1);
    bn_gcd(&g, &d, &m);
    bn_divmod(&q, NULL, &d, &g);
    seq_t v = bn_to_seq(&q);
    bn_free(&d); bn_free(&m); bn_free(&g); bn_free(&q);
    return v;
}
