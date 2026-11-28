/*
 * A126602  a(1)=2^3*5*7*29=8120; for n>1, a(n) = (-1)sigma(a(n-1)).
 * https://oeis.org/A126602
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 8120; a(n) = A049060(a(n-1)) for n > 1, where A049060(m)
 *            = Product_{p^e || m} (sigma(p^e) - 2). The sequence is cyclic
 *            with period 8, so n-1 is reduced mod 8
 * Range:     u8 none, u16 n <= 36, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A126602_f(seq_t m)
{
    seq_t result = 1;
    for (seq_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            seq_t s = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
                s += pw;
            }
            result *= (s - 2);
        }
    }
    if (m > 1) {
        result *= (m + 1 - 2);
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = 8120;
    idx_t steps = (n - 1) % 8;
    for (idx_t i = 0; i < steps; ++i) {
        v = A126602_f(v);
    }
    return v;
}
