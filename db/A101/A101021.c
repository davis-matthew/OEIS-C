/*
 * A101021  Table of denominators of coefficients of certain rational
 *          polynomials.
 * https://oeis.org/A101021
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac, tabl, easy
 * Formula:   a(n) = denominator of 2^m*C(r,m)^2/C(2m,m), where r =
 *            floor((sqrt(8n+1)-1)/2), m = n - r(r+1)/2
 * Range:     u8 n <= 19, u16 n <= 53, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A101021_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t A101021_binom(idx_t n, idx_t k)
{
    if (k > n)
        return (seq_t)0;
    if (k > n - k)
        k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i) {
        seq_t num = (seq_t)(n - k + i);
        seq_t den = (seq_t)i;
        seq_t g = A101021_gcd(num, den);
        num /= g;
        den /= g;
        res = res * num;
        res = res / den;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t m = n - r * (r + 1) / 2;
    if (m == 0)
        return (seq_t)1;

    seq_t d = A101021_binom(2 * m, m);
    seq_t b = A101021_binom(r, m);
    seq_t g;
    for (idx_t i = 0; i < m; ++i) {
        g = A101021_gcd(d, (seq_t)2);
        d /= g;
    }
    g = A101021_gcd(d, b);
    d /= g;
    g = A101021_gcd(d, b);
    d /= g;
    return d;
}
