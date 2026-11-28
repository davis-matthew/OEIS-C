/*
 * A135816  Alternating row sums of triangle A135814 (number of
 *          coincidence-free m-tuple lists of length n).
 * https://oeis.org/A135816
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{m=0..n} (-1)^m * T(n,m), where T(n,m) =
 *            Sum_{j=0..n-m} (-1)^(n-m-j) * binomial(n-m,j) * (j!)^m (A135814)
 * Range:     i8 n <= 5, i16 n <= 7, i32 n <= 9, i64 n <= 12, i128 n <= 15,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A135818_pw(seq_t base, idx_t e)
{
    seq_t r = (seq_t)1;
    while (e > 0) {
        if (e & 1) r = r * base;
        e >>= 1;
        if (e) base = base * base;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t total = (seq_t)0;
    for (idx_t m = 0; m <= n; ++m) {
        idx_t diff = n - m;
        seq_t binom = (seq_t)1;
        seq_t fact = (seq_t)1;
        seq_t t = (seq_t)0;
        for (idx_t j = 0; j <= diff; ++j) {
            seq_t term = binom * A135818_pw(fact, m);
            if ((diff - j) & 1) t -= term; else t += term;
            if (j < diff) {
                binom = binom * (seq_t)(diff - j) / (seq_t)(j + 1);
                fact = fact * (seq_t)(j + 1);
            }
        }
        if (m & 1) total -= t; else total += t;
    }
    return total;
}
