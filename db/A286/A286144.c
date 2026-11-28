/*
 * A286144  Compound filter: a(n) = T(A000010(n), A257993(n)), where T(n,k) is
 *          sequence A000027 used as a pairing function.
 * https://oeis.org/A286144
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(A000010(n), A257993(n)) = (2 + (u+v)^2 - u - 3v)/2 with u =
 *            phi(n), v = index of the least prime not dividing n
 * Range:     u8 n <= 28, u16 n <= 366, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* (The old code was wrong at multiples of 210, where the least prime not
   dividing n is prime(5) = 11 or later: a(210) = T(48, 5) = 1374.) */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, x = m, phi = m, p, v = 0;
    if (m < 1) return (seq_t)0;
    for (p = 2; p * p <= x; p++)
        if (x % p == 0) { while (x % p == 0) x /= p; phi -= phi / p; }
    if (x > 1) phi -= phi / x;
    for (p = 2; ; p++) {                       /* least prime not dividing n */
        uint64_t q;
        for (q = 2; q * q <= p && p % q; q++) ;
        if (q * q <= p) continue;
        v++;
        if (m % p) break;
    }
    {
        seq_t u = (seq_t)phi, w = (seq_t)v, s = u + w;
        return ((seq_t)2 + s * s - u - (seq_t)3 * w) / (seq_t)2;
    }
}
