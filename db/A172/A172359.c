/*
 * A172359  Triangle read by rows: T(n,k) = round(c(n)/(c(k)*c(n-k))) where c
 *          are partial products of a sequence defined in comments.
 * https://oeis.org/A172359
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, less
 * Formula:   T(n,k) = round(c(n)/(c(k) c(n-k))), c(n) = Prod_{j<=n} f(j), f(j) = f(j-2) + 4 f(j-3),
 *            f(0) = 0, f(1) = f(2) = 1 (exact rational, rounded half up)
 * Range:     u8 n <= 30, u16 n <= 48, u32 n <= 95, u64 n <= 177,
 *            u128 n <= 335, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void cprod(bn *x, uint64_t m)
{
    bn f[3] = {{0}, {0}, {0}}, t = {0};
    bn_set_u64(&f[0], 0); bn_set_u64(&f[1], 1); bn_set_u64(&f[2], 1);   /* f(j-3..j-1) rotate */
    bn_set_u64(x, 1);
    bn fj[1] = {{0}};
    for (uint64_t j = 1; j <= m; j++) {
        if (j <= 2) bn_set_u64(&fj[0], 1);
        else { bn_copy(&t, &f[0]); bn_mul_u32(&t, 4); bn_add(&fj[0], &f[1], &t); }   /* f(j) = f(j-2) + 4 f(j-3) */
        bn_mul(x, x, &fj[0]);
        if (j >= 3) { bn_copy(&f[0], &f[1]); bn_copy(&f[1], &f[2]); bn_copy(&f[2], &fj[0]); }
    }
    bn_free(&f[0]); bn_free(&f[1]); bn_free(&f[2]); bn_free(&t); bn_free(&fj[0]);
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    bn num = {0}, d1 = {0}, d2 = {0}, q = {0};
    cprod(&num, n); cprod(&d1, k); cprod(&d2, n - k);
    bn_mul(&d1, &d1, &d2);
    bn_add(&num, &num, &num); bn_add(&num, &num, &d1);
    bn_add(&d1, &d1, &d1);
    bn_divmod(&q, NULL, &num, &d1);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&d1); bn_free(&d2); bn_free(&q);
    return v;
}
