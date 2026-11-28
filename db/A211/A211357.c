/*
 * A211357  Triangle read by rows: T(n,k) is the number of noncrossing
 *          partitions up to rotation of an n-set that contain k singleton
 *          blocks.
 * https://oeis.org/A211357
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) with n = r(r+1)/2 + k, 0 <= k <= r; T(0,0) = 1;
 *            T(r,k) = (1/r)*(R(r-k)C(r,k) + Sum_{d|gcd(r,k), d>1} phi(d) C(r/d,k/d)
 *            A002426((r-k)/d)), R = Riordan numbers A005043 (A091867 - A171128 + the
 *            d = 1 term of the cycle-index sum); exact bignums
 * Range:     u8 n <= 56, u16 n <= 121, u32 n <= 303, u64 n <= 868,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   bignum, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"
#include "../utils/totient.h"

/* Riordan numbers: (m+1) R(m) = (m-1)(2R(m-1)+3R(m-2)), R(0)=1, R(1)=0 */
static void A211357_riordan(bn *x, idx_t m)
{
    bn a0 = {0}, a1 = {0}, t = {0};
    bn_set_u64(&a0, 1); bn_set_u64(&a1, 0);
    if (m == 0) { bn_copy(x, &a0); bn_free(&a0); bn_free(&a1); return; }
    for (idx_t i = 2; i <= m; i++) {
        bn_copy(&t, &a1); bn_mul_u32(&t, 2);
        bn_copy(x, &a0); bn_mul_u32(x, 3); bn_add(&t, &t, x);
        bn_mul_u64(&t, (uint64_t)(i - 1)); bn_divmod_u32(&t, (uint32_t)(i + 1));
        bn_copy(&a0, &a1); bn_copy(&a1, &t);
    }
    bn_copy(x, &a1);
    bn_free(&a0); bn_free(&a1); bn_free(&t);
}

/* central trinomial coefficients: i T(i) = (2i-1) T(i-1) + 3(i-1) T(i-2) */
static void A211357_trin(bn *x, idx_t m)
{
    bn a0 = {0}, a1 = {0}, t = {0};
    bn_set_u64(&a0, 1); bn_set_u64(&a1, 1);
    for (idx_t i = 2; i <= m; i++) {
        bn_copy(&t, &a1); bn_mul_u64(&t, (uint64_t)(2 * i - 1));
        bn_copy(x, &a0); bn_mul_u64(x, (uint64_t)(3 * (i - 1))); bn_add(&t, &t, x);
        bn_divmod_u32(&t, (uint32_t)i);
        bn_copy(&a0, &a1); bn_copy(&a1, &t);
    }
    bn_copy(x, &a1);
    bn_free(&a0); bn_free(&a1); bn_free(&t);
}

static void A211357_binom(bn *x, idx_t n, idx_t k)
{
    bn_set_u64(x, 1);
    for (idx_t i = 0; i < k; i++) { bn_mul_u64(x, (uint64_t)(n - i)); bn_divmod_u32(x, (uint32_t)(i + 1)); }
}

seq_t a(idx_t n)
{
    idx_t row = 0, rem = n;
    while (rem >= row + 1) { rem -= row + 1; ++row; }
    idx_t col = rem;
    if (row == 0) return (seq_t)1;

    bn s = {0}, t = {0}, u = {0};
    A211357_riordan(&s, row - col);
    A211357_binom(&t, row, col);
    bn_mul(&s, &s, &t);
    idx_t g = row, h = col;
    while (h) { idx_t q = g % h; g = h; h = q; }
    for (idx_t d = 2; d <= g; ++d) {
        if (g % d) continue;
        A211357_binom(&t, row / d, col / d);
        A211357_trin(&u, (row - col) / d);
        bn_mul(&t, &t, &u);
        bn_mul_u64(&t, (uint64_t)totient(d));
        bn_add(&s, &s, &t);
    }
    bn_divmod_u32(&s, (uint32_t)row);
    seq_t res = bn_to_seq(&s);
    bn_free(&s); bn_free(&t); bn_free(&u);
    return res;
}
