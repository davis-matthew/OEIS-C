/*
 * A276574  The infinite trunk of least squares beanstalk with reversed
 *          subsections.
 * https://oeis.org/A276574
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(0) = 0; a(1) = 3; for n > 1, k = A255131(a(n-1)); if k+1 is
 *            not a square then a(n) = k, else a(n) = (2+isqrt(k+1))^2 - 1.
 *            Computed by direct iteration
 * Range:     u8 n <= 91, u16 n <= 10028, u32 n <= 10028, u64 n <= 10028,
 *            u128 n <= 10028, big any n
 * Validated: full, pass, 10029 terms through n = 10028 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t t_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 1;
    while (hi <= 4294967295ULL && hi * hi <= x) hi <<= 1;
    if (hi > 4294967296ULL) hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = (lo + hi) >> 1;
        if (mid * mid <= x) lo = mid + 1; else hi = mid;
    }
    return lo - 1;
}

static bool t_two_squares(uint64_t n)
{
    uint64_t r = n;
    for (uint64_t p = 2; p <= r / p; ++p) {
        if (r % p == 0) {
            int e = 0;
            while (r % p == 0) { r /= p; ++e; }
            if ((p & 3) == 3 && (e & 1)) return false;
        }
    }
    if (r > 1 && (r & 3) == 3) return false;
    return true;
}

/* A255131: n minus least number of squares summing to n */
static uint64_t t_A255131(uint64_t n)
{
    if (n == 0) return 0;
    uint64_t s = t_isqrt(n);
    if (s * s == n) return n - 1;
    if (t_two_squares(n)) return n - 2;
    uint64_t t = n;
    while ((t & 3) == 0) t >>= 2;
    if ((t & 7) == 7) return n - 4;
    return n - 3;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t cur = 3;
    for (idx_t i = 2; i <= n; ++i) {
        uint64_t k = t_A255131(cur);
        uint64_t s = t_isqrt(k + 1);
        if (s * s == k + 1)
            cur = (s + 2) * (s + 2) - 1;
        else
            cur = k;
    }
    return (seq_t)cur;
}
