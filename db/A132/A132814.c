/*
 * A132814  A007318^(-1) * A132813.
 * https://oeis.org/A132814
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = Sum_{j=k..r}
 *            (-1)^(r-j)*binomial(r,j)*binomial(j,k)*binomial(j+1,k), where n
 *            = r*(r+1)/2 + k, 0 <= k <= r (inverse binomial transform of
 *            A132813)
 * Range:     u8 n <= 32, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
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
        seq_t term = binomial(r, j) * binomial(j, k) * binomial(j + 1, k);
        if (((r - j) & 1) == 0) pos += term;
        else neg += term;
    }
    return pos - neg;
}
