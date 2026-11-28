/*
 * A135857  Partial sums triangle based on A016777. Riordan convolution
 *          triangle ((1 + 2*x)/(1-x)^2, x/(1-x)).
 * https://oeis.org/A135857
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(n,k) = binomial(n,k) + 3*binomial(n,k+1), 0 <= k <= n; a(m) =
 *            T(r,k) with m = r*(r+1)/2 + k
 * Range:     u8 n <= 38, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n)
{
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;
    idx_t k = n - r * (r + 1) / 2;

    seq_t res = binomial(r, k);
    if (k + 1 <= r)
        res += (seq_t)3 * binomial(r, k + 1);
    return res;
}
