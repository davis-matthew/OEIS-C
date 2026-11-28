/*
 * A144955  Binomial transform of a modified version of A026729.
 * https://oeis.org/A144955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [k=0] + Sum_{i=0..k} C(n,i+k+1)*C(k,i), for n >= 0, 0
 *            <= k <= n; a(m) = T(r,k) with m = r*(r+1)/2 + k (binomial
 *            transform of the shifted A026729 triangle)
 * Range:     u8 n <= 38, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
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
        ++r;
    idx_t k = n - r * (r + 1) / 2;

    seq_t sum = (k == 0) ? (seq_t)1 : (seq_t)0;
    for (idx_t i = 0; i <= k; ++i) {
        idx_t top = i + k + 1;
        if (top > r)
            break;
        sum += binomial(r, top) * binomial(k, i);
    }
    return sum;
}
