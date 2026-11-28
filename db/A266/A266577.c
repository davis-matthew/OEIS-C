/*
 * A266577  Square array read by descending antidiagonals: T(n,k) = ((2^(n+1)
 *          + 1)^(k-1) + 1)/2.
 * https://oeis.org/A266577
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = ((2^(n+1) + 1)^(k-1) + 1)/2; descending antidiagonals, entry pos = 0..t-1
 *            of antidiagonal t has n = pos + 1, k = t - pos (exact)
 * Range:     u8 n <= 10, u16 n <= 29, u32 n <= 58, u64 n <= 124,
 *            u128 n <= 239, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, t = 1;
    while (t * (t + 1) / 2 < N) t++;
    uint64_t pos = N - (t - 1) * t / 2 - 1, row = pos + 1, col = t - pos;
    bn b = {0}, x = {0};
    bn_pow_u64(&b, 2, row + 1); bn_add_u64(&b, 1);
    bn_set_u64(&x, 1);
    for (uint64_t i = 1; i < col; i++) bn_mul(&x, &x, &b);
    bn_add_u64(&x, 1); bn_shr(&x, 1);
    seq_t v = bn_to_seq(&x);
    bn_free(&b); bn_free(&x);
    return v;
}
