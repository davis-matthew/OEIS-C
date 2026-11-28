/*
 * A110257  Numerators in the coefficients that form the odd-indexed partial
 *          quotients of the continued fraction representation of the inverse
 *          tangent of 1/x.
 * https://oeis.org/A110257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = (4*(n-1)+1)*A002894(n-1)/4^A000120(n-1), where A002894(m)
 *            = binomial(2m,m)^2
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 17, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A110257_gcd(seq_t a, seq_t b) {
    while (b != 0) {
        seq_t t = b;
        b = a % b;
        a = t;
    }
    return a;
}

seq_t a(idx_t n) {
    idx_t m = n - 1;
    unsigned pop = 0;
    idx_t t = m;
    while (t) { pop += (unsigned)(t & 1); t >>= 1; }

    /* c = binomial(2m, m), computed multiplicatively */
    seq_t c = 1;
    for (idx_t i = 0; i < m; i++) {
        seq_t num = 2 * (2 * (seq_t)i + 1);
        seq_t den = (seq_t)i + 1;
        seq_t g = A110257_gcd(num, den);
        num /= g;
        den /= g;
        /* den divides c */
        c = (c / den) * num;
    }
    /* 2-adic valuation of binomial(2m,m) is popcount(m): odd part */
    for (unsigned k = 0; k < pop; k++) c /= 2;
    return (4 * (seq_t)m + 1) * c * c;
}
