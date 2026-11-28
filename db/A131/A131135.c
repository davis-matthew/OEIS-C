/*
 * A131135  Denominator of (ordinary) expansion of log((x/2-1)/(x-1)).
 * https://oeis.org/A131135
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   log((x/2-1)/(x-1)) = Sum (2^n - 1)/(n 2^n) x^n, so a(n) = (n/g) 2^n with
 *            g = gcd(n, 2^n - 1); a(0) = 1
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 27, u64 n <= 58, u128 n <= 121,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 1;
    uint64_t r = 1 % N, b = 2 % N, e = N;      /* 2^n mod n */
    while (e) { if (e & 1) r = (unsigned __int128)r * b % N; b = (unsigned __int128)b * b % N; e >>= 1; }
    uint64_t g = g64(N, (r + N - 1) % N);
    seq_t v = (seq_t)(N / g);
    for (uint64_t i = 0; i < N; i++) v *= (seq_t)2;
    return v;
}
