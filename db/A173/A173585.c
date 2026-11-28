/*
 * A173585  Triangle T(n, k, q) = c(n, q)/(c(k, q)*c(n-k, q)), where c(n, q) =
 *          Product_{j=1..n} t(2*j, q), t(n, q) = (1/4)*( (2 + sqrt(q))^n + (2
 *          - sqrt(q))^n - 2 ), and q = 3, read by rows.
 * https://oeis.org/A173585
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Prod_{j=1..n-k} (T_{2j+2k}(2) - 1)/(T_{2j}(2) - 1), T_m Chebyshev
 *            (T_0 = 1, T_1 = 2, T_{m+1} = 4 T_m - T_{m-1}); exact
 * Range:     u8 n <= 10, u16 n <= 16, u32 n <= 23, u64 n <= 47, u128 n <= 82,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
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
    uint64_t M = 2 * n + 2;
    bn *T = (bn *)calloc(M + 1, sizeof(bn));
    bn_set_u64(&T[0], 1); bn_set_u64(&T[1], 2);
    for (uint64_t m = 1; m < M; m++) {             /* T_{m+1} = 4 T_m - T_{m-1} */
        bn_copy(&T[m + 1], &T[m]); bn_mul_u32(&T[m + 1], 4); bn_sub(&T[m + 1], &T[m + 1], &T[m - 1]);
    }
    bn num = {0}, den = {0}, t = {0}, q = {0};
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t j = 1; j <= n - k; j++) {
        bn_copy(&t, &T[2 * j + 2 * k]); bn_sub_u64(&t, 1); bn_mul(&num, &num, &t);
        bn_copy(&t, &T[2 * j]);         bn_sub_u64(&t, 1); bn_mul(&den, &den, &t);
    }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    for (uint64_t m = 0; m <= M; m++) bn_free(&T[m]);
    free(T);
    bn_free(&num); bn_free(&den); bn_free(&t); bn_free(&q);
    return v;
}
