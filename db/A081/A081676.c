/*
 * A081676  Largest perfect power <= n.
 * https://oeis.org/A081676
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max over k >= 2 of floor(n^(1/k))^k (1 for n < 4)
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* x^k capped: returns n+1 as soon as the power exceeds n (no overflow) */
static uint64_t cpow(uint64_t x, uint64_t k, uint64_t n)
{
    unsigned __int128 r = 1;
    for (uint64_t i = 0; i < k; i++) { r *= x; if (r > n) return n + 1; }
    return (uint64_t)r;
}

/* floor(n^(1/k)) for n >= 1, k >= 1 */
static uint64_t iroot(uint64_t n, uint64_t k)
{
    uint64_t lo = 1, hi = n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (cpow(mid, k, n) <= n) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static uint64_t bigomega64(uint64_t m)
{
    uint64_t c = 0;
    for (uint64_t p = 2; p * p <= m; p++) while (m % p == 0) { m /= p; c++; }
    return c + (m > 1);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, best = 1;
    for (uint64_t k = 2; ((uint64_t)1 << k) <= N && k < 64; k++) {
        uint64_t v = cpow(iroot(N, k), k, N);
        if (v > best) best = v;
    }
    return (seq_t)best;
}
