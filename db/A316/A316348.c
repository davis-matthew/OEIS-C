/*
 * A316348  a(n) is the smallest k > 1 such that gcd(k, m^k - m) = 1 for all m
 *          = 2,...,n.
 * https://oeis.org/A316348
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > 1 with gcd(k, m^k - m) = 1 for m = 2..n, i.e. m^k
 *            != m (mod p) for every prime p | k; k is odd, a(n) >= a(n-1)
 * Range:     u8 n <= 9, u16 n <= 249, u32 n <= 306, u64 n <= 306,
 *            u128 n <= 306, big any n
 * Validated: full, pass, 305 terms through n = 306 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* (The old code got the test wrong for some k: a(58) = 4757, not 5063.) */
static uint64_t A316348_pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) { if (e & 1) r = (uint64_t)((unsigned __int128)r * b % m); b = (uint64_t)((unsigned __int128)b * b % m); e >>= 1; }
    return r;
}

static int A316348_ok(uint64_t k, uint64_t n)
{
    uint64_t x = k, p;
    for (p = 2; x > 1; p++) {
        if (p * p > x) p = x;
        if (x % p) continue;
        while (x % p == 0) x /= p;
        {
            uint64_t m;
            for (m = 2; m <= n; m++)
                if (A316348_pw(m, k, p) == m % p) return 0;
        }
    }
    return 1;
}

static uint64_t A316348_lastn = 0, A316348_lastk = 3;

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, k;
    if (N < 2) return (seq_t)2;
    k = (N >= A316348_lastn) ? A316348_lastk : 3;   /* a(n) is nondecreasing */
    if (k % 2 == 0) k++;
    while (!A316348_ok(k, N)) k += 2;
    A316348_lastn = N; A316348_lastk = k;
    return (seq_t)k;
}
