/*
 * A132478  A007318^(-1) * [4*A007318^(2) - 3*A000012].
 * https://oeis.org/A132478
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 4*C(n,k) - 3*(-1)^(n-k)*C(n-1,k-1) for n>=1, k>=1;
 *            T(n,0)=4 for n>=1; T(0,0)=1; a(m)=T(r,k), m=r(r+1)/2+k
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

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;
    idx_t k = n - r * (r + 1) / 2;

    if (r == 0) return (seq_t)1;
    if (k == 0) return (seq_t)4;

    seq_t big = binomial(r, k);
    seq_t small = binomial(r - 1, k - 1);
    if (((r - k) & 1) == 0)
        return (big * 4) - (small * 3);
    return (big * 4) + (small * 3);
}
