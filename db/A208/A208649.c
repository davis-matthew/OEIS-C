/*
 * A208649  (1/n)*A073617(n+1).
 * https://oeis.org/A208649
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n)*A073617(n+1) = Product_{k=0..floor((n+1)/2), k!=1}
 *            binomial(n+1-k,k), since the k=1 factor is binomial(n,1) = n
 * Range:     u8 n <= 7, u16 n <= 9, u32 n <= 12, u64 n <= 17, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    seq_t result = 1;
    idx_t kmax = (n + 1) / 2;
    for (idx_t k = 0; k <= kmax; ++k) {
        if (k == 1) continue;
        result = result * binomial(n + 1 - k, k);
    }
    return result;
}
