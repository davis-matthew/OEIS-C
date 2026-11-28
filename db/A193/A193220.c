/*
 * A193220  Denominators of the fourth row of Akiyama-Tanigawa algorithm
 *          leading to Bernoulli numbers A164555(n)/A027642(n).
 * https://oeis.org/A193220
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of n*(n+1)/((n+2)*(n+3)*(n+4)), in lowest
 *            terms (row 3 of the Akiyama-Tanigawa table, 0-based rows)
 * Range:     u8 n <= 3, u16 n <= 36, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A193220_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t r = x % y;
        x = y;
        y = r;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t j = (seq_t)n;
    seq_t num = j * (j + 1);
    seq_t den = (j + 2) * (j + 3) * (j + 4);
    if (num == 0) return (seq_t)1;
    seq_t g = A193220_gcd(den, num);
    return den / g;
}
