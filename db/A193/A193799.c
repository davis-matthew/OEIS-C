/*
 * A193799  Mirror of the triangle A193798.
 * https://oeis.org/A193799
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A193799 is A193798 with each row reversed, w(n,n-k). A193798 row
 *            r (r>=1), m=r-1: T(r,k) = C(m,k)*2^(m-k)*3^k for k<=m, T(r,r) =
 *            5^m; row 0 is 1
 * Range:     u8 n <= 14, u16 n <= 35, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   binomial, isqrt, pow2, pow3
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/isqrt.h"
#include "../utils/pow2.h"
#include "../utils/pow3.h"

static seq_t A193799_pow5(idx_t e)
{
    seq_t result = 1;
    seq_t base = 5;
    while (e)
    {
        if (e & 1)
            result *= base;
        e >>= 1;
        if (e)
            base *= base;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    idx_t r = (isqrt(8 * n + 1) - 1) >> 1;
    idx_t T_r = r * (r + 1) / 2;
    idx_t k = n - T_r;
    idx_t j = r - k; /* mirrored position */
    idx_t m = r - 1;

    if (j <= m)
    {
        seq_t res = binomial(m, j) * pow2(m - j);
        res *= pow3(j);
        return res;
    }
    return A193799_pow5(m);
}
