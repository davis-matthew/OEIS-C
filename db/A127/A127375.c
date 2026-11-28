/*
 * A127375  Triangle A126988 * A054521, as infinite lower triangular matrices.
 * https://oeis.org/A127375
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j|n, j>=k, gcd(j,k)=1} n/j, i.e. A126988 * A054521
 *            as triangles, read by rows; a(n) = T(r,k) for row r, column k
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A127375_gcd(idx_t x, idx_t y)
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
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;
    idx_t prev = (idx_t)((unsigned __int128)(r - 1) * r / 2);
    idx_t k = n - prev;

    seq_t result = 0;
    for (idx_t j = k; j <= r; ++j) {
        if (r % j == 0 && A127375_gcd(j, k) == 1)
            result += (seq_t)(r / j);
    }
    return result;
}
