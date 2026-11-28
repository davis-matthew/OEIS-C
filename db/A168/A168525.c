/*
 * A168525  Triangle of coefficients of g.f. a*(1+x)^n +
 *          b*(1-x)^(n+2)*polylog(-n-1, x)/x + 2^n*c*(1-x)^(n+1)*LerchPhi(x,
 *          -n, 1/2), with a = 65/2, b = -162/2, c = 135/2.
 * https://oeis.org/A168525
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (65/2) C(n,k) - 81 S1 + (135/2) S2, S1 = Sum_{j<=k} (-1)^(k-j) C(n+2,k-j)(j+1)^(n+1),
 *            S2 = Sum_{j<=k} (-1)^(k-j) C(n+1,k-j)(2j+1)^n (coefficients of the g.f.; exact)
 * Range:     u8 n <= 6, u16 n <= 16, u32 n <= 48, u64 n <= 142, u128 n <= 417,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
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

/* signed multi-limb accumulator: value = pos - neg */
static void sadd(bn *pos, bn *neg, const bn *t, int negative) { if (negative) bn_add(neg, neg, t); else bn_add(pos, pos, t); }
/* fold pos - neg (any sign) into seq_t */
static seq_t sfold(bn *pos, bn *neg)
{
    if (bn_cmp(pos, neg) >= 0) { bn_sub(pos, pos, neg); return bn_to_seq(pos); }
    bn_sub(neg, neg, pos); return (seq_t)0 - bn_to_seq(neg);
}

/* T(n,k) = (A C(n,k) + B S1 + D S2) / 2 with S1 = Sum_{j<=k} (-1)^(k-j) C(n+2,k-j) (j+1)^(n+1),
   S2 = Sum_{j<=k} (-1)^(k-j) C(n+1,k-j) (2j+1)^n; A = 65, B = -162, D = 135 (exact) */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    const int64_t A = 65, B = -162, D = 135;
    bn pos = {0}, neg = {0}, t = {0}, u = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    binom(&t, n, k); bn_mul_u64(&t, (uint64_t)(A < 0 ? -A : A)); sadd(&pos, &neg, &t, A < 0);
    for (uint64_t j = 0; j <= k; j++) {
        int s = (int)((k - j) & 1);
        binom(&t, n + 2, k - j); bn_pow_u64(&u, j + 1, n + 1); bn_mul(&t, &t, &u);
        bn_mul_u64(&t, (uint64_t)(B < 0 ? -B : B)); sadd(&pos, &neg, &t, s ^ (B < 0));
        binom(&t, n + 1, k - j); bn_pow_u64(&u, 2 * j + 1, n); bn_mul(&t, &t, &u);
        bn_mul_u64(&t, (uint64_t)(D < 0 ? -D : D)); sadd(&pos, &neg, &t, s ^ (D < 0));
    }
    int sgn = bn_cmp(&pos, &neg) < 0;
    if (sgn) bn_sub(&t, &neg, &pos); else bn_sub(&t, &pos, &neg);
    bn_shr(&t, 1);
    seq_t v = bn_to_seq(&t);
    bn_free(&pos); bn_free(&neg); bn_free(&t); bn_free(&u);
    return sgn ? (seq_t)0 - v : v;
}
