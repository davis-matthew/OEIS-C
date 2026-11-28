/*
 * A173917  A double product sequence based on a=2; f(n,a) = f(n-1,a) +
 *          a*f(n-2,a).
 * https://oeis.org/A173917
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Prod_{i=1..k} ((q^(n+1-i)-1)/(q^i-1)) ((q^(n+2-i)-1)/(q^(i+1)-1)), q = -2 (exact)
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 39, u64 n <= 81, u128 n <= 143,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* |(-2)^m - 1| = 2^m - 1 (m even, positive), 2^m + 1 (m odd, negative) */
static int qm1(bn *x, uint64_t m)
{
    bn_pow_u64(x, 2, m);
    if (m & 1) { bn_add_u64(x, 1); return 1; }
    bn_sub_u64(x, 1);
    return 0;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    bn num = {0}, den = {0}, t = {0}, q = {0};
    int neg = 0;
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t i = 1; i <= k; i++) {
        neg ^= qm1(&t, n + 1 - i); bn_mul(&num, &num, &t);
        neg ^= qm1(&t, n + 2 - i); bn_mul(&num, &num, &t);
        neg ^= qm1(&t, i);         bn_mul(&den, &den, &t);
        neg ^= qm1(&t, i + 1);     bn_mul(&den, &den, &t);
    }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&t); bn_free(&q);
    return neg ? (seq_t)0 - v : v;
}
