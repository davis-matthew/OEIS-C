/*
 * A132149  Duplicate of A129235.
 * https://oeis.org/A132149
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 2*sigma(n+1) - tau(n+1) (A129235 shifted by one; sigma =
 *            sum of divisors, tau = number of divisors)
 * Range:     i8 n <= 6, i16 n <= 6, i32 n <= 6, i64 n <= 6, i128 n <= 6,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t x = n + 1;
    seq_t sigma = 1, tau = 1;
    for (idx_t p = 2; p <= x / p; ++p)
    {
        if (x % p != 0)
            continue;
        seq_t term = 1, pw = 1;
        idx_t e = 0;
        while (x % p == 0)
        {
            x /= p;
            ++e;
            pw *= (seq_t)p;
            term += pw;
        }
        sigma *= term;
        tau *= (seq_t)(e + 1);
    }
    if (x > 1)
    {
        sigma *= ((seq_t)x + 1);
        tau *= 2;
    }
    return sigma * 2 - tau;
}
