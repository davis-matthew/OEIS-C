/*
 * A079891  a(n) = gcd(n, A079890(n)).
 * https://oeis.org/A079891
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, A079890(n)), A079890(n) = least m > n with
 *            bigomega(m) = bigomega(n)+1; found by search with trial-division
 *            factoring
 * Range:     u8 n <= 255, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A079891_bigomega(uint64_t m)
{
    unsigned c = 0;
    uint64_t p;
    while ((m & 1) == 0 && m > 1) { m >>= 1; c++; }
    for (p = 3; p * p <= m; p += 2) {
        while (m % p == 0) { m /= p; c++; }
    }
    if (m > 1) c++;
    return c;
}

static uint64_t A079891_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    unsigned target = A079891_bigomega(N) + 1;
    uint64_t m = N + 1;
    while (A079891_bigomega(m) != target) m++;
    return (seq_t)A079891_gcd(N, m);
}
