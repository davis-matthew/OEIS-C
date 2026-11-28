/*
 * A336646  a(n) = n - A326144(n).
 * https://oeis.org/A336646
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n - A326144(n), where A326144(n) = gcd(n - rad(n),
 *            |sigma(n) - rad(n) - n|)
 * Range:     u8 n <= 107, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A326144_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t A326144_a(idx_t n)
{
    if (n == 0) return 0;
    seq_t sigma = 1;
    seq_t rad = 1;
    idx_t m = n;
    idx_t p;

    for (p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            sigma *= term;
            rad *= (seq_t)p;
        }
    }
    if (m > 1) {
        sigma *= ((seq_t)m + 1);
        rad *= (seq_t)m;
    }

    seq_t u = (seq_t)n - rad;
    seq_t s = rad + (seq_t)n;
    seq_t d = (sigma >= s) ? (sigma - s) : (s - sigma);
    return A326144_gcd(u, d);
}

seq_t a(idx_t n)
{
    return (seq_t)n - A326144_a(n);
}
