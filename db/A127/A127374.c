/*
 * A127374  Triangle, row sums = A029935.
 * https://oeis.org/A127374
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{j=k..r, j|r, gcd(j,k)=1} phi(r/j), i.e. A054523 *
 *            A054521 as lower triangular matrices; a(n) = T(r,k) with n =
 *            r(r-1)/2 + k, 1 <= k <= r
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/totient.h"

static idx_t A127374_gcd(idx_t x, idx_t y)
{
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* find row r: smallest r with r(r+1)/2 >= n */
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - (r - 1) * r / 2;

    seq_t sum = 0;
    for (idx_t j = k; j <= r; ++j) {
        if (r % j != 0) continue;
        if (A127374_gcd(j, k) != 1) continue;
        sum += totient(r / j);
    }
    return sum;
}
