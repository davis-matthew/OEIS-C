/*
 * A128306  Triangle read by rows: A054521 * A007318 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A128306
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=1..n, gcd(j,n)=1} binomial(j-1,k-1), 1<=k<=n,
 *            read by rows (A054521 * A007318)
 * Range:     u8 n <= 71, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   binomial, gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((idx_t)(r * (r + 1) / 2) < n)
        r++;
    idx_t k = n - (r - 1) * r / 2;

    seq_t sum = 0;
    for (idx_t j = k; j <= r; j++) {
        if (gcd_u64((uint64_t)j, (uint64_t)r) == 1)
            sum += binomial(j - 1, k - 1);
    }
    return sum;
}
