/*
 * A120113  Bi-diagonal inverse of number triangle A120101.
 * https://oeis.org/A120113
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 1 if k = n; T(n,k) = -A120114(n-1) if k = n-1; else 0.
 *            a(m) is the triangle T read by rows, with A120114(j) =
 *            lcm(1..2j+4)/lcm(1..2j+2)
 * Range:     i8 n <= 2077, i16 n <= 5150, i32 n <= 5150, i64 n <= 5150,
 *            i128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A120114_prime_power_factor(uint64_t m)
{
    if (m <= 1) return 0;
    uint64_t p = 0;
    for (uint64_t d = 2; d * d <= m; ++d) {
        if (m % d == 0) { p = d; break; }
    }
    if (p == 0) return m;
    while (m % p == 0) m /= p;
    return (m == 1) ? p : 0;
}

static seq_t A120114_a(idx_t n)
{
    seq_t res = 1;
    uint64_t m1 = 2 * (uint64_t)n + 3;
    uint64_t m2 = 2 * (uint64_t)n + 4;
    uint64_t p1 = A120114_prime_power_factor(m1);
    uint64_t p2 = A120114_prime_power_factor(m2);
    if (p1) res *= (seq_t)p1;
    if (p2) res *= (seq_t)p2;
    return res;
}

seq_t a(idx_t n)
{
    /* find the largest row r with r(r+1)/2 <= n by binary search */
    uint64_t N = (uint64_t)n;
    uint64_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * (mid + 1) / 2 <= N) lo = mid; else hi = mid - 1;
    }
    uint64_t r = lo;
    uint64_t k = N - r * (r + 1) / 2;
    if (k == r) return (seq_t)1;
    if (r >= 1 && k == r - 1) return -A120114_a((idx_t)(r - 1));
    return (seq_t)0;
}
