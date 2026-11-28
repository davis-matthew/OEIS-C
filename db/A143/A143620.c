/*
 * A143620  Triangle read by rows, square of A054521, 1<=k<=n.
 * https://oeis.org/A143620
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} [gcd(n,j)=1]*[gcd(j,k)=1], 1<=k<=n, i.e.
 *            the matrix square of A054521, read by rows
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A143620_gcd(idx_t x, idx_t y)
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
    idx_t low = 1, high = n;
    if (high > (idx_t)6074000999ULL)
        high = (idx_t)6074000999ULL;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        idx_t t = mid * (mid + 1) / 2;
        if (t >= n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;
    idx_t k = n - (r - 1) * r / 2;

    seq_t sum = 0;
    for (idx_t j = k; j <= r; j++) {
        if (A143620_gcd(r, j) == 1 && A143620_gcd(j, k) == 1)
            sum++;
    }
    return sum;
}
