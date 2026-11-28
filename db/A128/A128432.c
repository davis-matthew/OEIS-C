/*
 * A128432  Triangle read by rows: A128407 * A054521.
 * https://oeis.org/A128432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = mu(n) if gcd(n,k) = 1, else 0 (1 <= k <= n); read by
 *            rows, a(n) = T(r,k) with r(r-1)/2 < n <= r(r+1)/2
 * Range:     i8 n <= 55, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A128432_mu(uint64_t m)
{
    int cnt = 0;
    if (m == 1) return 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            ++cnt;
        }
    }
    if (m > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

static uint64_t A128432_gcd(uint64_t a, uint64_t b)
{
    while (b) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = n;
    if (hi > 6074000999ULL) hi = 6074000999ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        uint64_t t = mid * (mid + 1) / 2;
        if (t >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - r * (r - 1) / 2;
    if (A128432_gcd(r, k) != 1) return (seq_t)0;
    return (seq_t)A128432_mu(r);
}
