/*
 * A351557  a(n) = gcd(sigma(n), A019565(n)).
 * https://oeis.org/A351557
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(sigma(n), A019565(n)) = product of prime(i+1) over set bits i of n dividing sigma(n)
 * Range:     u8 n <= 233, u16 n <= 60924, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, s = 0;
    for (uint64_t d = 1; d * d <= N; d++) if (N % d == 0) { s += d; if (d * d != N) s += N / d; }
    seq_t r = 1;
    uint64_t m = N, p = 1;
    while (m) {
        do { p++; } while (({ int c = 1; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { c = 0; break; } !c; }));
        if ((m & 1) && s % p == 0) r *= (seq_t)p;
        m >>= 1;
    }
    return r;
}
