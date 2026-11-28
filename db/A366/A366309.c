/*
 * A366309  The number of infinitary divisors of n that are terms of A366243.
 * https://oeis.org/A366309
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult
 * Formula:   multiplicative with a(p^e) = 2^A139352(e), A139352(e) = number of
 *            1 bits of e at odd positions
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code looked only at bit 1 of e (a(256) came out 1; it is 2). */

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
            r *= (seq_t)((uint64_t)1 << __builtin_popcountll(e & 0xAAAAAAAAAAAAAAAAULL));
        }
    }
    return r;
}
