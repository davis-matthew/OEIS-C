/*
 * A066325  Coefficients of unitary Hermite polynomials He_n(x).
 * https://oeis.org/A066325
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, tabl
 * Formula:   T(r,k) = (-1)^t r! / (k! t! 2^t) for t = (r-k)/2 an integer, else 0 (exact)
 * Range:     i8 n <= 37, i16 n <= 79, i32 n <= 211, i64 n <= 563,
 *            i128 n <= 1544, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2;
    if ((r - k) & 1) return 0;
    uint64_t t = (r - k) / 2;
    bn x = {0};
    bn_set_u64(&x, 1);
    for (uint64_t i = k + 1; i <= r; i++) bn_mul_u64(&x, i);          /* r!/k! */
    for (uint64_t i = 2; i <= t; i++) bn_divmod_u32(&x, (uint32_t)i); /* / t! (exact stepwise) */
    bn_shr(&x, (int)t);                                              /* / 2^t */
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return (t & 1) ? (seq_t)0 - v : v;
}
