/*
 * A194531  Numerator of row 4 in A051714(n) or row 3 in A176672(n).
 * https://oeis.org/A194531
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of n*(n+1)/((n+2)*(n+3)*(n+4)) (row 3 of the
 *            Akiyama-Tanigawa table from 1/(k+1), k=n)
 * Range:     u8 n <= 15, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A194531_gcd(seq_t x, seq_t y)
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
    seq_t m = (seq_t)n;
    seq_t num = m * (m + 1);
    if (num == 0) return (seq_t)0;
    for (int i = 2; i <= 4; i++) {
        seq_t f = m + (seq_t)i;
        seq_t g = A194531_gcd(num, f);
        num /= g;
    }
    return num;
}
