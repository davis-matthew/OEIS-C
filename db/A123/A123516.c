/*
 * A123516  Triangle read by rows: T(n,k) = (-1)^k * n! * 2^(n-2*k) *
 *          binomial(n,k) * binomial(2*k,k) (0<=k<=n).
 * https://oeis.org/A123516
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = (-1)^k n! 2^(n-2k) C(n,k) C(2k,k), 0 <= k <= n (exact; 2^(n-2k) may be
 *            a fraction, the product is an integer)
 * Range:     i8 n <= 9, i16 n <= 20, i32 n <= 46, i64 n <= 123, i128 n <= 333,
 *            big any n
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
    uint64_t k = N - n * (n + 1) / 2;
    bn x = {0}, y = {0};
    binom(&x, n, k); binom(&y, 2 * k, k);
    bn_mul(&x, &x, &y);
    for (uint64_t i = 2; i <= n; i++) bn_mul_u64(&x, i);
    if (n >= 2 * k) bn_shl(&x, (int)(n - 2 * k)); else bn_shr(&x, (int)(2 * k - n));
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return (k & 1) ? (seq_t)0 - v : v;
}
