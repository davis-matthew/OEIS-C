/*
 * A121362  Expansion of
 *          eta(q)*eta(q^6)*eta(q^10)*eta(q^15)/(eta(q^3)*eta(q^5)) in powers
 *          of q.
 * https://oeis.org/A121362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, mult
 * Formula:   multiplicative with a(2^e) = a(3^e) = a(5^e) = (-1)^e; a(p^e) =
 *            e+1 if p = 1, 4 (mod 15); (-1)^e (e+1) if p = 2, 8 (mod 15); (1 +
 *            (-1)^e)/2 if p = 7, 11, 13, 14 (mod 15) (Somos)
 * Range:     i8 n <= 1000, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code had the right rule per prime but a factoring loop that
   counted 11^2 = 121 wrongly (a(121) = 1, not 2). */
static int64_t A121362_pp(uint64_t p, uint64_t e)
{
    int64_t s = (e % 2 == 0) ? 1 : -1;
    unsigned r;
    if (p == 2 || p == 3 || p == 5) return s;
    r = (unsigned)(p % 15);
    if (r == 1 || r == 4) return (int64_t)e + 1;
    if (r == 2 || r == 8) return s * ((int64_t)e + 1);
    return (e % 2 == 0) ? 1 : 0;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, p;
    seq_t r = 1;
    if (n < 1) return (seq_t)0;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (e) r *= (seq_t)A121362_pp(p, e);
    }
    if (m > 1) r *= (seq_t)A121362_pp(m, 1);
    return r;
}
