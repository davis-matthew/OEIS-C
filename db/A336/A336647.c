/*
 * A336647  a(n) = n - A336566(n).
 * https://oeis.org/A336647
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = n - A336566(n), A336566(n) = gcd(|A057723(n)-n|,
 *            |n-A308135(n)|)
 * Range:     i8 n <= 130, i16 n <= 16199, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A336647_gcd(seq_t x, seq_t y)
{
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t m = (uint64_t)n;
    seq_t sigma = (seq_t)1;
    seq_t core = (seq_t)1;

    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            seq_t sum_all = (seq_t)1;
            seq_t pw = (seq_t)1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                sum_all += pw;
            }
            sigma *= sum_all;
            core *= (sum_all - (seq_t)1);
        }
    }
    if (m > 1) {
        sigma *= ((seq_t)m + (seq_t)1);
        core *= (seq_t)m;
    }

    seq_t nn = (seq_t)n;
    seq_t d1 = core - nn;
    seq_t S = sigma - core;
    seq_t d2 = nn - S;
    return nn - A336647_gcd(d1, d2);
}
