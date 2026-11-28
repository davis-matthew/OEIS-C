/*
 * A077455  a(n) = sigma_4(n^4)/sigma(n^4).
 * https://oeis.org/A077455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult
 * Formula:   multiplicative: a(p^e) = [(p^(4e+1)+1)/(p+1)] [(p^(8e+2)+1)/(p^2+1)], each an
 *            alternating geometric sum
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 6, u64 n <= 40, u128 n <= 1626,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* (x^m + 1)/(x + 1) = Sum_{i=0..m-1} (-x)^i for odd m: sums and products
   only, so exact mod 2^w in fixed widths */
static seq_t alt(uint64_t x, uint64_t m)
{
    seq_t s = 0, t = 1;
    for (uint64_t i = 0; i < m; i++) {
        if (i & 1) s -= t; else s += t;
        t *= (seq_t)x;
    }
    return s;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t r = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        r *= alt(p, 4 * e + 1) * alt(p * p, 4 * e + 1);
    }
    return r;
}
