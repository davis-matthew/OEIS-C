/*
 * A134397  A077018 * A007318.
 * https://oeis.org/A134397
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} (1 + j*(n-j))*C(j,k), where A077018
 *            triangle row n is 1 + k*(n-k); a(m) = T(r,k), m = r(r+1)/2 + k
 * Range:     u8 n <= 29, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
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
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t total = 0;
    for (idx_t j = k; j <= r; j++) {
        seq_t m = (seq_t)1 + (seq_t)j * (seq_t)(r - j);
        total += m * binomial(j, k);
    }
    return total;
}
