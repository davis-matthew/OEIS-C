/*
 * A049479  Smallest prime dividing 2^n - 1.
 * https://oeis.org/A049479
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest prime divisor of 2^n - 1: 3 for even n; 2^n - 1
 *            when n is a Mersenne exponent; otherwise the least q = 2kp + 1, p
 *            a prime factor of n, with 2^n == 1 (mod q)
 * Range:     u8 n <= 12, u16 n <= 16, u32 n <= 60, u64 n <= 88, u128 n <= 100,
 *            big n <= 100
 * Validated: full, timeout, 99 terms through n = 100 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/powmod_u64.h"

/* The old code tried the primes below 10^6 and then returned 2^n - 1 for
   every prime n (a(67) = 193707721, not 2^67 - 1). A prime q | 2^n - 1 has
   order d | n, d > 1, so q == 1 (mod 2p) for a prime p | d; scanning those
   q for each p | n and keeping the least hit gives the smallest prime (a
   composite hit has a smaller prime factor that is also hit). No bound is
   imposed: a large least factor means a long search. */
static const uint32_t A049479_mexp[] = {   /* 2^p - 1 prime: all p < 57885161 */
    2, 3, 5, 7, 13, 17, 19, 31, 61, 89, 107, 127, 521, 607, 1279, 2203, 2281,
    3217, 4253, 4423, 9689, 9941, 11213, 19937, 21701, 23209, 44497, 86243,
    110503, 132049, 216091, 756839, 859433, 1257787, 1398269, 2976221,
    3021377, 6972593, 13466917, 20996011, 24036583, 25964951, 30402457,
    32582657, 37156667, 42643801, 43112609};

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, m = N, p, best = 0;
    size_t i;
    if (n < 2) return (seq_t)0;
    if (N % 2 == 0) return (seq_t)3;
    for (i = 0; i < sizeof A049479_mexp / sizeof A049479_mexp[0]; i++)
        if (A049479_mexp[i] == N) {
            seq_t r = 1;
            uint64_t j;
            for (j = 0; j < N; j++) r *= 2;
            return r - 1;
        }
    for (p = 3; m > 1; p += 2) {
        if (p > m / p) p = m;                  /* what is left is prime */
        if (m % p) continue;
        while (m % p == 0) m /= p;
        uint64_t q;
        for (q = 2 * p + 1; best == 0 || q < best; q += 2 * p)
            if (powmod_u64(2, N, q) == 1) { best = q; break; }
    }
    return (seq_t)best;
}
