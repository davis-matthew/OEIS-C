/*
 * A361175  The sum of the exponential infinitary divisors of n.
 * https://oeis.org/A361175
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   multiplicative with a(p^e) = sum of p^d over the infinitary
 *            divisors d of e (each prime exponent of d a bitwise subset of
 *            that of e)
 * Range:     u8 n <= 171, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code took unitary divisors of e (prime exponents 0 or all) for infinitary ones; they differ from e = 8, whose infinitary divisors are 1, 2, 4, 8. */
static seq_t ipow_s(seq_t b, uint64_t e)
{
    seq_t r = 1;
    while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
    return r;
}

/* d is an infinitary divisor of e: d | e and every prime exponent of d is a
   bitwise subset of the matching exponent of e */
static int inf_div(uint64_t d, uint64_t e)
{
    uint64_t q;
    if (e % d) return 0;
    for (q = 2; d > 1; q++) {
        uint64_t f = 0, g = 0;
        while (e % q == 0) { e /= q; f++; }
        while (d % q == 0) { d /= q; g++; }
        if ((g & f) != g) return 0;
    }
    return 1;
}

static seq_t A361175_pp(seq_t p, uint64_t e)
{
    seq_t s = 0;
    uint64_t d;
    for (d = 1; d <= e; d++)
        if (inf_div(d, e)) s += ipow_s(p, d);
    return s;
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
            r *= A361175_pp(p, e);
        }
    }
    return r;
}
