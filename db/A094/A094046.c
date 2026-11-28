/*
 * A094046  Triangle read by rows: T(n,k) is the number of noncrossing
 *          connected graphs on n nodes on a circle, having exactly k
 *          four-sided faces, n>=2, 0<=k<=floor(n/2)-1.
 * https://oeis.org/A094046
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(r,k) = C(r+k-2,k) Sum_{i=0..floor((r-2k-2)/3)} C(r+k+i-2,i) C(4r-4-k-i, r-2k-2-3i)
 *            / (r-1); row r >= 2 holds k = 0..floor(r/2)-1 (exact)
 * Range:     u8 n <= 7, u16 n <= 17, u32 n <= 43, u64 n <= 133, u128 n <= 443,
 *            big any n
 * Validated: full, pass, 2500 terms through n = 2501 (2026-11-25)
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
    uint64_t N = (uint64_t)idx - 2, r = 2, cum = 0;
    while (cum + r / 2 <= N) { cum += r / 2; r++; }
    uint64_t k = N - cum;
    bn s = {0}, t = {0}, u = {0}, q = {0}, d = {0};
    bn_set_u64(&s, 0);
    if (r >= 2 * k + 2)
        for (uint64_t i = 0; 3 * i <= r - 2 * k - 2; i++) {
            binom(&t, r + k + i - 2, i);
            binom(&u, 4 * r - 4 - k - i, r - 2 * k - 2 - 3 * i);
            bn_mul(&t, &t, &u);
            bn_add(&s, &s, &t);
        }
    binom(&t, r + k - 2, k);
    bn_mul(&s, &s, &t);
    bn_set_u64(&d, r - 1);
    bn_divmod(&q, NULL, &s, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&s); bn_free(&t); bn_free(&u); bn_free(&q); bn_free(&d);
    return v;
}
