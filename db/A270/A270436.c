/*
 * A270436  a(1) = 1, for n > 1, a(n) = A020639(n)^A065621(A067029(n)) *
 *          a(A028234(n)).
 * https://oeis.org/A270436
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   multiplicative with a(p^e) = p^A065621(e), A065621(e) = (e-1)
 *            XOR (2e-1)
 * Range:     u8 n <= 23, u16 n <= 124, u32 n <= 6143, u64 n <= 12167,
 *            u128 n <= 12167, big any n
 * Validated: full, pass, 12167 terms through n = 12167 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code guessed A065621(e) from a pattern that fails at e = 7 (it is 11, so a(128) = 2^11). */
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
            r *= ipow_s(p, (e - 1) ^ (2 * e - 1));
        }
    }
    return r;
}
