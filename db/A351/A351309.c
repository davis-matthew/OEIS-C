/*
 * A351309  Sum of the 4th powers of the square divisors of n.
 * https://oeis.org/A351309
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult
 * Formula:   multiplicative with a(p^e) = Sum_{i=0..floor(e/2)} p^(8i) (products and sums only)
 * Range:     u8 n <= 3, u16 n <= 15, u32 n <= 255, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t r = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        seq_t p8 = 1, s = 1, t = 1;
        for (int i = 0; i < 8; i++) p8 *= (seq_t)p;
        for (uint64_t i = 1; i <= e / 2; i++) { t *= p8; s += t; }
        r *= s;
    }
    return r;
}
