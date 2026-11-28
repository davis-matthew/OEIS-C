/*
 * A333926  The sum of recursive divisors of n.
 * https://oeis.org/A333926
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   multiplicative with a(p^k) = 1 + sum_{d in R(k)} p^d, R(k) the
 *            recursive divisors of k: R(1) = {1}, and for k = prod q^f, R(k) =
 *            {prod q^g : each g = 0 or g in R(f)}
 * Range:     u8 n <= 119, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old table counted d as a recursive divisor of k whenever it was one of a smaller exponent dividing k, so R(8) got 4 (a(256) = 279, not 263). */
static seq_t ipow_s(seq_t b, uint64_t e)
{
    seq_t r = 1;
    while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
    return r;
}

/* is d a recursive divisor of k: d | k and every exponent of d is 0 or a
   recursive divisor of the matching exponent of k */
static int A333926_isrec(uint64_t d, uint64_t k)
{
    uint64_t q;
    if (k % d) return 0;
    for (q = 2; d > 1; q++) {
        uint64_t f = 0, g = 0;
        while (k % q == 0) { k /= q; f++; }
        while (d % q == 0) { d /= q; g++; }
        if (g && !A333926_isrec(g, f)) return 0;
    }
    return 1;
}

static seq_t A333926_pp(seq_t p, uint64_t k)
{
    seq_t s = 1;
    uint64_t d;
    for (d = 1; d <= k; d++)
        if (A333926_isrec(d, k)) s += ipow_s(p, d);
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
            r *= A333926_pp(p, e);
        }
    }
    return r;
}
