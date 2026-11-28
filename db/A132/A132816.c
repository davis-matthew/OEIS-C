/*
 * A132816  Triangle read by rows: A007318^(-1) * A132812.
 * https://oeis.org/A132816
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} (-1)^(n-j)*C(n,j)*C(j+1,k+1)*C(j+1,k),
 *            0<=k<=n; a(m)=T(r,k), m=r(r+1)/2+k
 * Range:     u8 n <= 24, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t pos = 0, neg = 0;
    for (idx_t j = k; j <= r; j++) {
        seq_t t = binomial(r, j) * binomial(j + 1, k + 1) * binomial(j + 1, k);
        if (((r - j) & 1) == 0) pos += t;
        else neg += t;
    }
    return pos - neg;
}
