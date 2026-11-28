/*
 * A354989  a(n) = 1 if A345993(n) < A345992(n), otherwise 0.
 * https://oeis.org/A354989
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if gcd(n,m+1) < gcd(n,m), else 0, where m = A344005(n)
 *            is the smallest positive m with n | m*(m+1) (found by linear
 *            search)
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A354989_g(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)0;
    uint64_t m;
    for (m = 1; m < N; ++m) {
        unsigned __int128 pr = (unsigned __int128)m * (m + 1);
        if (pr % N == 0) break;
    }
    return (seq_t)(A354989_g(N, m + 1) < A354989_g(N, m) ? 1 : 0);
}
