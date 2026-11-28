/*
 * A348999  a(n) = A348929(A276086(n)), where A348929(n) = gcd(n, A003959(n)),
 *          A003959 is multiplicative with a(p^e) = (p+1)^e, and A276086 gives
 *          the prime product form of primorial base expansion of n.
 * https://oeis.org/A348999
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   x = A276086(n) = Prod p^d_p (primorial base digits d_p of n): a(n) = gcd(x, Prod (p+1)^d_p)
 *            = Prod p^min(d_p, Sum_q d_q v_p(q+1))
 * Range:     u8 n <= 4682, u16 n <= 11550, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t nth_prime_small(uint64_t i)      /* prime(i), i >= 1 */
{
    uint64_t c = 0, p = 1;
    while (c < i) { p++; int pr = 1; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; } c += pr; }
    return p;
}

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n, P[64], Dg[64];
    int c = 0;
    for (uint64_t i = 1; t; i++) { P[c] = nth_prime_small(i); Dg[c] = t % P[c]; t /= P[c]; c++; }
    seq_t r = 1;
    for (int i = 0; i < c; i++) {
        if (!Dg[i]) continue;
        uint64_t p = P[i], v = 0;
        for (int j = 0; j < c; j++) {                 /* v_p(Prod (q+1)^d_q) */
            uint64_t q = P[j] + 1, e = 0;
            while (q % p == 0) { q /= p; e++; }
            v += e * Dg[j];
        }
        for (uint64_t e = 0; e < (v < Dg[i] ? v : Dg[i]); e++) r *= (seq_t)p;
    }
    return r;
}
