/*
 * A187952  Positions of 1 in A187950; complement of A187951.
 * https://oeis.org/A187952
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least M such that Sum_{m=1..M} A187950(m) >= n, where
 *            Sum_{m=1..M} A187950(m) = floor((M+1)*phi) + floor((M+2)*phi) +
 *            floor((M+3)*phi) + floor((M+4)*phi) - 14 - 6*M, phi =
 *            (1+sqrt(5))/2. Found by binary search on M
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128_a187952;

/* floor(sqrt(x)) for x < 2^128; the root fits in 64 bits, so mid*mid cannot overflow */
static u128_a187952 A187952_isqrt(u128_a187952 x)
{
    u128_a187952 lo = 0, hi = (((u128_a187952)1) << 64) - 1;
    while (lo < hi) {
        u128_a187952 mid = (lo + hi + 1) >> 1;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

/* floor(m*phi) = floor((m + floor(sqrt(5*m^2)))/2) */
static u128_a187952 A187952_fphi(u128_a187952 m)
{
    return (m + A187952_isqrt((u128_a187952)5 * m * m)) / 2;
}

/* number of 1's among A187950(1..M) */
static u128_a187952 A187952_count(u128_a187952 M)
{
    u128_a187952 s = A187952_fphi(M + 1) + A187952_fphi(M + 2)
                   + A187952_fphi(M + 3) + A187952_fphi(M + 4);
    return s - 14 - 6 * M;
}

seq_t a(idx_t n)
{
    u128_a187952 target = (u128_a187952)n;
    u128_a187952 lo = 1, hi = 3 * target + 10;
    while (lo < hi) {
        u128_a187952 mid = (lo + hi) / 2;
        if (A187952_count(mid) >= target) hi = mid; else lo = mid + 1;
    }
    return (seq_t)lo;
}
