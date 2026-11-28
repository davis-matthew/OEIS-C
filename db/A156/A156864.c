/*
 * A156864  Triangle read by rows: T(n, k) = 2^k - binomial(n+1, k+1) -
 *          ((2*k-n)/(k+1)) * binomial(n+1, k).
 * https://oeis.org/A156864
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 2^k - C(n+1,k+1) - (2k-n) C(n+1,k)/(k+1), rows n >= 1, k = 1..n (exact)
 * Range:     i8 n <= 35, i16 n <= 135, i32 n <= 527, i64 n <= 2079,
 *            i128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    bn p = {0}, b1 = {0}, x = {0};
    bn_pow_u64(&p, 2, k);
    binom(&b1, n + 1, k + 1);
    binom(&x, n + 1, k);
    int neg = 2 * k < n;                                    /* sign of (2k - n) */
    bn_mul_u64(&x, neg ? n - 2 * k : 2 * k - n);
    bn_divmod_u32(&x, (uint32_t)(k + 1));
    seq_t v = bn_to_seq(&p) - bn_to_seq(&b1);
    v = neg ? v + bn_to_seq(&x) : v - bn_to_seq(&x);
    bn_free(&p); bn_free(&b1); bn_free(&x);
    return v;
}
