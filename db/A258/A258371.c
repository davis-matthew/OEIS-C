/*
 * A258371  Triangle read by rows: T(n,k) is number of ways of arranging n
 *          indistinguishable points on an n X n square grid such that k rows
 *          contain at least one point.
 * https://oeis.org/A258371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = C(r,k) Sum_{e=0..k} (-1)^e C(k,e) C((k-e) r, r); rows r >= 1, k = 1..r (exact)
 * Range:     u8 n <= 7, u16 n <= 17, u32 n <= 39, u64 n <= 97, u128 n <= 264,
 *            big any n
 * Validated: full, pass, 1830 terms through n = 1830 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, r = 1;
    while (r * (r + 1) / 2 < N) r++;
    uint64_t k = N - (r - 1) * r / 2;
    bn pos = {0}, neg = {0}, t = {0}, u = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    for (uint64_t e = 0; e <= k; e++) {
        binom(&t, k, e); binom(&u, (k - e) * r, r);
        bn_mul(&t, &t, &u);
        if (e & 1) bn_add(&neg, &neg, &t); else bn_add(&pos, &pos, &t);
    }
    bn_sub(&pos, &pos, &neg);
    binom(&t, r, k);
    bn_mul(&pos, &pos, &t);
    seq_t v = bn_to_seq(&pos);
    bn_free(&pos); bn_free(&neg); bn_free(&t); bn_free(&u);
    return v;
}
