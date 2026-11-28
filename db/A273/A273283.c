/*
 * A273283  Least prime not less than the geometric mean of all prime divisors
 *          of n counted with multiplicity.
 * https://oeis.org/A273283
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   least prime >= ceiling(n^(1/Omega(n))) (n >= 2)
 * Range:     u8 n <= 256, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t cpow(uint64_t x, uint64_t k, uint64_t n)       /* x^k, capped at n+1 */
{
    unsigned __int128 r = 1;
    for (uint64_t i = 0; i < k; i++) { r *= x; if (r > n) return n + 1; }
    return (uint64_t)r;
}
static uint64_t iroot(uint64_t n, uint64_t k)                  /* floor(n^(1/k)) */
{
    uint64_t lo = 1, hi = n;
    while (lo < hi) { uint64_t mid = lo + (hi - lo + 1) / 2; if (cpow(mid, k, n) <= n) lo = mid; else hi = mid - 1; }
    return lo;
}
static uint64_t bigomega64(uint64_t m)
{
    uint64_t c = 0;
    for (uint64_t p = 2; p * p <= m; p++) while (m % p == 0) { m /= p; c++; }
    return c + (m > 1);
}
static int isprime64(uint64_t m)
{
    if (m < 2) return 0;
    for (uint64_t q = 2; q * q <= m; q++) if (m % q == 0) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, k = bigomega64(N), r = iroot(N, k);
    if (cpow(r, k, N) != N) r++;                        /* ceiling */
    while (!isprime64(r)) r++;
    return (seq_t)r;
}
