/*
 * A057075  Table read by antidiagonals of T(n,k)=floor(n^n/k) with n,k >= 1.
 * https://oeis.org/A057075
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = floor(n^n / k), read by antidiagonals (exact)
 * Range:     u8 n <= 9, u16 n <= 27, u32 n <= 54, u64 n <= 135, u128 n <= 377,
 *            big any n
 * Validated: full, pass, 9870 terms through n = 9870 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t pos = N - d * (d - 1) / 2 - 1, i = pos + 1, j = d - pos;
    bn p = {0}, q = {0}, k = {0};
    bn_pow_u64(&p, i, i);
    bn_set_u64(&k, j);
    bn_divmod(&q, NULL, &p, &k);
    seq_t v = bn_to_seq(&q);
    bn_free(&p); bn_free(&q); bn_free(&k);
    return v;
}
