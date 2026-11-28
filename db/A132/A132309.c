/*
 * A132309  A007318^(-1) * A132307.
 * https://oeis.org/A132309
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=k..n} (-1)^(n-i) * C(n,i) * (2^(i-k+1)*C(i,k) -
 *            1); a(m) = T(r,k), m = r(r+1)/2 + k (inverse binomial transform
 *            of A132307)
 * Range:     u8 n <= 48, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t pos = 0, neg = 0;
    for (idx_t i = k; i <= r; i++) {
        seq_t b = pow2(i - k + 1) * binomial(i, k) - (seq_t)1;
        seq_t term = binomial(r, i) * b;
        if (((r - i) & 1) == 0)
            pos += term;
        else
            neg += term;
    }
    return pos - neg;
}
