/*
 * A134318  A007318 * A134317.
 * https://oeis.org/A134318
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = w(k) * Sum_{j=k..n, j≡k mod 2} C(n,j), with w(0)=1,
 *            w(k)=2^(k-1) for k>=1; a(m)=T(n,k), m=n(n+1)/2+k (A007318 *
 *            A134317)
 * Range:     u8 n <= 31, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t s = 0;
    for (idx_t j = k; j <= r; j += 2)
        s += binomial(r, j);

    if (k >= 1) {
        for (idx_t i = 0; i + 1 < k; i++)
            s *= 2;
    }
    return s;
}
