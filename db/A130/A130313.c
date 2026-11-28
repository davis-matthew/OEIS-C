/*
 * A130313  A000012 * A054523.
 * https://oeis.org/A130313
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{m=1..floor(r/k)} phi(m), read by rows (1 <= k <=
 *            r); a(n) = T(r,k) with r(r-1)/2 < n <= r(r+1)/2, k = n -
 *            r(r-1)/2
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t r = 1;
    /* find row r: r(r-1)/2 < n <= r(r+1)/2 */
    while ((uint64_t)r * (r + 1) / 2 < n) {
        if (r > 4 && (uint64_t)(r * 2) * (r * 2 + 1) / 2 < n) r *= 2;
        else r++;
    }
    while (r > 1 && (uint64_t)r * (r - 1) / 2 >= n) r--;
    uint64_t k = n - r * (r - 1) / 2;
    uint64_t q = r / k;
    seq_t s = 0;
    for (uint64_t m = 1; m <= q; m++)
        s += totient((idx_t)m);
    return s;
}
