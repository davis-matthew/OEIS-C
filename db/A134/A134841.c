/*
 * A134841  Triangle read by rows: first n terms of n-th row of an array
 *          formed by A126988 * A053731(transform).
 * https://oeis.org/A134841
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = (r/g)*sigma(g), g = gcd(r,c), 1<=c<=r; flattened row by
 *            row: a(n) = T(r,c) with r(r-1)/2 <= n < r(r+1)/2, c = n -
 *            r(r-1)/2 + 1
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A134841_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static seq_t A134841_sigma(uint64_t m)
{
    seq_t result = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            seq_t term = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) result *= ((seq_t)m + 1);
    return result;
}

seq_t a(idx_t n)
{
    /* find row r (1-based): r(r-1)/2 <= n < r(r+1)/2 */
    uint64_t lo = 1, hi = 6000000000ULL; /* r(r+1)/2 fits in uint64 */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        uint64_t tri = mid * (mid + 1) / 2;
        if (tri > (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t c = (uint64_t)n - r * (r - 1) / 2 + 1;
    uint64_t g = A134841_gcd(r, c);
    return (seq_t)(r / g) * A134841_sigma(g);
}
