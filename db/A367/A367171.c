/*
 * A367171  The sum of divisors of the largest unitary divisor of n that is a
 *          term of A138302.
 * https://oeis.org/A367171
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult
 * Formula:   multiplicative with a(p^e) = (p^(A048298(e)+1) - 1)/(p - 1),
 *            A048298(e) = e if e is a power of 2, else 0
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code treated only small e as powers of 2 (a(256) = 511). */
static seq_t ipow_s(seq_t b, uint64_t e)
{
    seq_t r = 1;
    while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
    return r;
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
            r *= ((e & (e - 1)) == 0 ? (ipow_s(p, e + 1) - 1) / (p - 1) : (seq_t)1);
        }
    }
    return r;
}
