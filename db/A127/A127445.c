/*
 * A127445  Triangle defined by the matrix product A126988 * A127368, read by
 *          rows.
 * https://oeis.org/A127445
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} A126988(n,j)*A127368(j,k), 1<=k<=n; i.e.
 *            T(n,k) = k * Sum_{j=k..n, j|n, gcd(j,k)=1} n/j; a(n) read by
 *            rows
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A127445_gcd(idx_t x, idx_t y)
{
    while (y) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    /* row r: smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t r = lo;
    idx_t prev = (idx_t)((unsigned __int128)(r - 1) * r / 2);
    idx_t k = n - prev;

    seq_t sum = 0;
    for (idx_t j = k; j <= r; j++) {
        if (r % j == 0 && A127445_gcd(j, k) == 1)
            sum += (seq_t)(r / j);
    }
    return sum * (seq_t)k;
}
