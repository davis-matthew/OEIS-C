/*
 * A126136  Binomial transform of A107430.
 * https://oeis.org/A126136
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} binomial(n,j)*binomial(j,floor(k/2)), read
 *            by rows (0<=k<=n); A126136 = P*A107430
 * Range:     u8 n <= 29, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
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
    uint64_t r = 0;
    uint64_t start = 0; /* index of first element in row r */
    while (start + r + 1 <= (uint64_t)n) {
        start += r + 1;
        r++;
    }
    uint64_t k = (uint64_t)n - start;
    uint64_t h = k >> 1;
    seq_t sum = 0;
    for (uint64_t j = k; j <= r; j++) {
        sum += binomial((idx_t)r, (idx_t)j) * binomial((idx_t)j, (idx_t)h);
    }
    return sum;
}
