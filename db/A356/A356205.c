/*
 * A356205  T(n,k) are the numerators of the coefficients of the Legendre
 *          polynomials of degree n, with increasing exponents, where T(n,k)
 *          is a triangle read by rows.
 * https://oeis.org/A356205
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, frac
 * Formula:   P_n(x) = 2^-n Sum_k (-1)^k C(n,k) C(2n-2k,n) x^(n-2k); row n lists the numerators of the
 *            coefficients of x^0..x^n (exact)
 * Range:     i8 n <= 24, i16 n <= 60, i32 n <= 180, i64 n <= 551,
 *            i128 n <= 1935, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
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
    uint64_t e = N - n * (n + 1) / 2;                 /* exponent of x */
    if ((n - e) & 1) return 0;
    uint64_t k = (n - e) / 2;
    bn c = {0}, t = {0};
    binom(&c, n, k); binom(&t, 2 * n - 2 * k, n);
    bn_mul(&c, &c, &t);
    int z = bn_is_zero(&c) ? 0 : bn_ctz(&c);
    bn_shr(&c, z < (int)n ? z : (int)n);              /* numerator of c / 2^n */
    seq_t v = bn_to_seq(&c);
    bn_free(&c); bn_free(&t);
    return (k & 1) ? (seq_t)0 - v : v;
}
