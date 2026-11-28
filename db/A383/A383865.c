/*
 * A383865  The number of divisors d of n having the property that for every
 *          prime p dividing n the p-adic valuation of d is either 0 or an
 *          infinitary divisor of the p-adic valuation of n.
 * https://oeis.org/A383865
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult
 * Formula:   multiplicative with a(p^e) = 1 + A037445(e), A037445(e) = number
 *            of infinitary divisors of e = 2^(sum of the binary weights of
 *            the prime exponents of e)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code counted the infinitary divisors of e with a rule that is right only below e = 8 (a(256) = 1 + 4 = 5). */

static uint64_t A383865_ninf(uint64_t e)
{
    uint64_t q, w = 0;
    for (q = 2; e > 1; q++) {
        uint64_t f = 0;
        while (e % q == 0) { e /= q; f++; }
        w += (uint64_t)__builtin_popcountll(f);
    }
    return (uint64_t)1 << w;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, P;
    seq_t r = 1;
    if (n < 1) return (seq_t)0;
    for (P = 2; m > 1; P = (P == 2 ? 3 : P + 2)) {
        uint64_t e = 0;
        if (P > m / P) P = m;                 /* what is left is prime */
        while (m % P == 0) { m /= P; e++; }
        if (e) {
            seq_t p = (seq_t)P;
            r *= (seq_t)(1 + A383865_ninf(e));
        }
    }
    return r;
}
