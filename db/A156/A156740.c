/*
 * A156740  Triangle T(n, k, m) = round( Product_{j=0..m} binomial(2*(n+j),
 *          2*(k+j))/binomial( 2*(n-k+j), 2*j) ), where m = 7, read by rows.
 * https://oeis.org/A156740
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = round(Prod_{j=0..7} b(n+j,k+j)/b(n-k+j,j)), b(n,k) = C(2n,2k) (exact
 *            rational product, rounded half up)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 22, u64 n <= 48, u128 n <= 125,
 *            big any n
 * Validated: full, pass, 496 terms through n = 495 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)
{
    if (k > m) { bn_set_u64(x, 0); return; }
    if (k > m - k) k = m - k;
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(x, m - k + i); bn_divmod_u32(x, (uint32_t)i); }
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    bn num = {0}, den = {0}, t = {0}, q = {0};
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t j = 0; j <= 7; j++) {
        binom(&t, 2 * (n + j), 2 * (k + j)); bn_mul(&num, &num, &t);
        binom(&t, 2 * (n - k + j), 2 * j);   bn_mul(&den, &den, &t);
    }
    bn_add(&num, &num, &num); bn_add(&num, &num, &den);   /* floor((2N + D)/(2D)) */
    bn_add(&den, &den, &den);
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&t); bn_free(&q);
    return v;
}
