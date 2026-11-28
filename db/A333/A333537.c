/*
 * A333537  Greatest prime factor of A332559.
 * https://oeis.org/A333537
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = greatest prime factor of A332559(n), where A332559(n) = n
 *            + k + 1 and k is the smallest k >= 0 such that n*(n+1)*...*(n+k)
 *            is divisible by n+k+1 (found by search)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A333537_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static bool A333537_isprime(uint64_t m)
{
    if (m < 2) return false;
    if (m % 2 == 0) return m == 2;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

static uint64_t A333537_k(uint64_t n)
{
    for (uint64_t k = 0;; ++k) {
        uint64_t M = n + k + 1;
        if (A333537_isprime(M)) continue;
        uint64_t r = M;
        for (uint64_t i = n; i <= n + k; ++i) {
            r /= A333537_gcd(r, i);
            if (r == 1) return k;
        }
    }
}

static uint64_t A333537_gpf(uint64_t m)
{
    uint64_t best = 1;
    while (m % 2 == 0) { best = 2; m /= 2; }
    for (uint64_t d = 3; d * d <= m; d += 2) {
        while (m % d == 0) { best = d; m /= d; }
    }
    if (m > 1) best = m;
    return best;
}

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    uint64_t v = nn + A333537_k(nn) + 1;
    return (seq_t)A333537_gpf(v);
}
