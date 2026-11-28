/*
 * A079867  a(1)=1 and for n>1: floor(n^(1/Omega(n)))^Omega(n), where Omega(n)
 *          is the total number of prime factors of n (A001222).
 * https://oeis.org/A079867
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(n^(1/Omega(n)))^Omega(n), a(1) = 1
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
    if (n <= 1) return 1;
    uint64_t k = bigomega64((uint64_t)n), r = iroot((uint64_t)n, k);
    return (seq_t)cpow(r, k, (uint64_t)n);       /* r^k <= n */
}
