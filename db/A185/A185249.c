/*
 * A185249  Triangle read by rows: Table III.5 of Myriam de Sainte-Catherine's
 *          1983 thesis.
 * https://oeis.org/A185249
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, nonn
 * Formula:   T(n,k) = Prod_{1<=i<=j<=k} (n-k+i+j)/(i+j) if n-k is even, else 0 (exact)
 * Range:     u8 n <= 39, u16 n <= 70, u32 n <= 128, u64 n <= 241,
 *            u128 n <= 451, big any n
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
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    if ((n - k) & 1) return 0;
    bn num = {0}, den = {0}, q = {0};
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t i = 1; i <= k; i++)
        for (uint64_t j = i; j <= k; j++) { bn_mul_u64(&num, n - k + i + j); bn_mul_u64(&den, i + j); }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&q);
    return v;
}
