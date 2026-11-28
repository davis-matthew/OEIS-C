/*
 * A174669  Sequence A154690 adjusted to leading
 *          one:t(n,m)=A154690(n,m)-A154690(n,0)+1.
 * https://oeis.org/A174669
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, uned
 * Formula:   a(n) = t(r,k) = (2^(r-k)+2^k)*binomial(r,k) - 2^r, where row r
 *            and column k = n - r(r+1)/2, 0<=k<=r (since A154690(r,0)=2^r+1)
 * Range:     u8 n <= 23, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   binomial, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n > r)
    {
        n -= r + 1;
        r++;
    }
    idx_t k = n;
    seq_t v = (pow2(r - k) + pow2(k)) * binomial(r, k);
    return v - pow2(r);
}
