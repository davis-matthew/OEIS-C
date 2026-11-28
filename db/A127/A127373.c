/*
 * A127373  Triangle, row sums = A023896, left column = A053570.
 * https://oeis.org/A127373
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j<=n, k|j, gcd(n,j)=1} phi(j/k), i.e. A054521 *
 *            A054523 as lower triangular matrices; read by rows
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A127373_gcd(idx_t a, idx_t b)
{
    while (b) { idx_t t = a % b; a = b; b = t; }
    return a;
}

static idx_t A127373_phi(idx_t m)
{
    idx_t phi = m, t = m;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            phi = phi / p * (p - 1);
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) phi = phi / t * (t - 1);
    return phi;
}

seq_t a(idx_t n)
{
    /* row r: smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        /* mid*(mid+1)/2 >= n without overflow for reasonable n */
        if ((mid % 2 == 0 ? (mid / 2) * (mid + 1) : mid * ((mid + 1) / 2)) >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t r = lo;
    idx_t prev = (r % 2 == 0) ? (r / 2) * (r - 1) : r * ((r - 1) / 2);
    idx_t k = n - prev;

    seq_t sum = 0;
    for (idx_t m = 1; m * k <= r; ++m) {
        if (A127373_gcd(r, m * k) == 1)
            sum += (seq_t)A127373_phi(m);
    }
    return sum;
}
