/*
 * A348052  Triangle T(j,k) of denominators of relativistically added
 *          fractional velocities w(u,v)=(u+v)/(u*v+1), with velocities
 *          enumerated by the Farey series, i.e., u(m) = v(m) =
 *          A007305(m)/A007306(m), m>=2.
 * https://oeis.org/A348052
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, frac, tabl
 * Formula:   T(j,k) = denominator of w = (u+v)/(u*v+1) in lowest terms, u =
 *            A007305(j)/A007306(j), v = A007305(k)/A007306(k), 2<=k<=j; i.e.
 *            (q1*q2+p1*p2)/gcd(p1*q2+p2*q1, q1*q2+p1*p2); triangle read by
 *            rows, a(2) = T(2,2)
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007305_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    idx_t k = n - 1;
    int m = 0;
    while ((k >> (m + 1)) != 0) m++;
    idx_t p = k - ((idx_t)1 << m);
    seq_t ln = 0, ld = 1, rn = 1, rd = 1;
    for (int b = m - 1; b >= 0; b--) {
        seq_t mn = ln + rn, md = ld + rd;
        if ((p >> b) & 1) {
            ln = mn; ld = md;
        } else {
            rn = mn; rd = md;
        }
    }
    return ln + rn;
}

static seq_t A007306_stern(idx_t m) {
    seq_t x = 1, y = 0;
    while (m > 0) {
        if (m & 1) y += x;
        else x += y;
        m >>= 1;
    }
    return y;
}

static seq_t A007306_a(idx_t n) {
    if (n == 0) return 1;
    return A007306_stern(2 * n - 1);
}

static seq_t A348052_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    idx_t flat = n - 2;
    idx_t r = 1;
    while ((r * (r + 1)) / 2 <= flat) r++;
    idx_t off = flat - (r * (r - 1)) / 2;
    idx_t j = r + 1;
    idx_t k = 2 + off;
    seq_t p1 = A007305_a(j), q1 = A007306_a(j);
    seq_t p2 = A007305_a(k), q2 = A007306_a(k);
    seq_t num = p1 * q2 + p2 * q1;
    seq_t den = q1 * q2 + p1 * p2;
    seq_t g = A348052_gcd(num, den);
    return den / g;
}
