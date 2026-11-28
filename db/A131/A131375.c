/*
 * A131375  A007318 + A046854 - A049310.
 * https://oeis.org/A131375
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k) + C(floor((n+k)/2),k) - |A049310(n,k)|, i.e.
 *            T(n,k) = C(n,k) + (n+k odd ? C((n+k-1)/2,k) : 0); a(m) = T(r,k),
 *            m = r(r+1)/2 + k
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial, isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/isqrt.h"

seq_t a(idx_t n) {
    idx_t r = (isqrt(8 * n + 1) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    while (r > 0 && r * (r + 1) / 2 > n) r--;
    idx_t k = n - r * (r + 1) / 2;

    seq_t res = binomial(r, k);
    if (((r + k) & 1U) != 0)
        res += binomial((r + k) / 2, k);
    return res;
}
