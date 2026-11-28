/*
 * A193770  Table T(m,n) = (5^m + 3^n)/2, m,n = 0,1,2,..., read by
 *          antidiagonals.
 * https://oeis.org/A193770
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(m,n) = (5^m + 3^n)/2; antidiagonal i lists j = 0..i with m = j, n = i - j (exact)
 * Range:     u8 n <= 13, u16 n <= 43, u32 n <= 134, u64 n <= 433,
 *            u128 n <= 1651, big any n
 * Validated: full, pass, 5050 terms through n = 5049 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, i = 0;
    while ((i + 1) * (i + 2) / 2 <= N) i++;
    uint64_t j = N - i * (i + 1) / 2;
    bn x = {0}, y = {0};
    bn_pow_u64(&x, 5, j); bn_pow_u64(&y, 3, i - j);
    bn_add(&x, &x, &y); bn_shr(&x, 1);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
