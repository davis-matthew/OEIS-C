/*
 * A134505  Replace 0's with 1's in triangle A049310, and take absolute
 *          values.
 * https://oeis.org/A134505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = |A049310(n-1)| with 0 replaced by 1; row r, col k
 *            (0<=k<=r) of the triangle: T(r,k) = binomial((r+k)/2, k) if r+k
 *            even, else 1
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/binomial.h"

static idx_t A134505_row(idx_t m)
{
    /* largest r with r(r+1)/2 <= m */
    idx_t r = (idx_t)((__builtin_sqrt(8.0 * (double)m + 1.0) - 1.0) / 2.0);
    while ((unsigned __int128)r * (r + 1) / 2 > m) r--;
    while ((unsigned __int128)(r + 1) * (r + 2) / 2 <= m) r++;
    return r;
}

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = A134505_row(m);
    idx_t k = m - (idx_t)((unsigned __int128)r * (r + 1) / 2);
    if ((r + k) & 1U)
        return (seq_t)1;
    return binomial((r + k) / 2, k);
}
