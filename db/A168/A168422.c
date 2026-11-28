/*
 * A168422  Number triangle with row sums given by quadruple factorial numbers
 *          A001813.
 * https://oeis.org/A168422
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = (1/k!) Sum_{j=k..n} (-1)^(j-k) (2n-j)!/((n-j)! (j-k)!) (exact)
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 44, u64 n <= 119, u128 n <= 324,
 *            big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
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

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    /* Sum over j of (2n-j)!/((n-j)! (j-k)!) times n!/n!: each term is scaled by
       n!/(j-k)! (an integer), the signed total divided once by n! k! */
    bn pos = {0}, neg = {0}, t = {0}, d = {0}, q = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    bn F = {0};
    bn_set_u64(&F, 1);
    for (uint64_t i = 2; i <= n; i++) bn_mul_u64(&F, i);                       /* n! */
    for (uint64_t j = k; j <= n; j++) {
        bn_set_u64(&t, 1);
        for (uint64_t i = n - j + 1; i <= 2 * n - j; i++) bn_mul_u64(&t, i);
        for (uint64_t i = j - k + 1; i <= n; i++) bn_mul_u64(&t, i);           /* * n!/(j-k)! */
        sadd(&pos, &neg, &t, (int)((j - k) & 1));
    }
    for (uint64_t i = 2; i <= k; i++) bn_mul_u64(&F, i);                       /* n! k! */
    int sgn = bn_cmp(&pos, &neg) < 0;
    if (sgn) bn_sub(&t, &neg, &pos); else bn_sub(&t, &pos, &neg);
    bn_divmod(&q, NULL, &t, &F);
    seq_t v = bn_to_seq(&q);
    bn_free(&pos); bn_free(&neg); bn_free(&t); bn_free(&d); bn_free(&q); bn_free(&F);
    return sgn ? (seq_t)0 - v : v;
}
