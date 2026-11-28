/*
 * A185945  Riordan array ( (1/(1-x))^m , x*A000108(x) ), m =4.
 * https://oeis.org/A185945
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   R(n,0) = C(n+3,3); R(n,k) = k Sum_{i=0..n-k} C(i+3,3) C(2(n-i)-k-1, n-i-1)/(n-i) (exact)
 * Range:     u8 n <= 21, u16 n <= 66, u32 n <= 210, u64 n <= 703,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-25)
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
    bn s = {0}, t = {0}, u = {0};
    if (k == 0) { binom(&s, n + 3, 3); seq_t v = bn_to_seq(&s); bn_free(&s); return v; }
    bn_set_u64(&s, 0);
    for (uint64_t i = 0; i + k <= n; i++) {
        binom(&t, i + 3, 3);
        binom(&u, 2 * (n - i) - k - 1, n - i - 1);
        bn_mul(&t, &t, &u);
        bn_mul_u64(&t, k);
        bn_divmod_u32(&t, (uint32_t)(n - i));      /* k C(2m-k-1, m-1)/m is a ballot number */
        bn_add(&s, &s, &t);
    }
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t); bn_free(&u);
    return v;
}
