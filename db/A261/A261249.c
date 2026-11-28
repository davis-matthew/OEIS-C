/*
 * A261249  Number of classes of proper solutions of the Pell equation x^2 -
 *          D(n) y^2 = +4 for D(n) = A079896(n), n >= 1.
 * https://oeis.org/A261249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of classes of proper solutions of x^2 - D*y^2 = 4
 *            with D = A079896(n). Computed from continued fractions. For D =
 *            4d, a(n) is 1 if the fundamental y of u^2 - d*y^2 = 1 is odd,
 *            else 0. For D = 1 (mod 4), a(n) is 2 if the denominator parity
 *            of the first unit convergent of (1+sqrt(D))/...
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A261249_fsq(seq_t x)
{
    if (x <= (seq_t)1) return x;
    seq_t lo = 1, hi = x / 2 + 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

static seq_t A261249_D(idx_t n)
{
    idx_t found = 0;
    seq_t c = 1;
    while (true) {
        seq_t m4 = c % (seq_t)4;
        if (m4 == 0 || m4 == 1) {
            seq_t r = A261249_fsq(c);
            if (r * r != c) {
                ++found;
                if (found == n) return c;
            }
        }
        ++c;
    }
}

seq_t a(idx_t n)
{
    seq_t D = A261249_D(n);
    if (D % (seq_t)4 == 0) {
        seq_t d = D / 4;
        seq_t a0 = A261249_fsq(d);
        seq_t m = 0, dd = 1, ak = a0;
        idx_t L = 0;
        while (ak != 2 * a0) {
            m = dd * ak - m;
            dd = (d - m * m) / dd;
            ak = (a0 + m) / dd;
            L++;
        }
        idx_t N = (L % 2 == 0) ? L - 1 : 2 * L - 1;
        unsigned q1 = 0, q2 = 1;
        m = 0; dd = 1; ak = a0;
        for (idx_t k = 0;; k++) {
            unsigned am = (unsigned)(ak & 1);
            unsigned q = (am * q1 + q2) & 1;
            q2 = q1; q1 = q;
            if (k == N) break;
            m = dd * ak - m;
            dd = (d - m * m) / dd;
            ak = (a0 + m) / dd;
        }
        return (q1 & 1) ? (seq_t)1 : (seq_t)0;
    } else {
        seq_t s = A261249_fsq(D);
        seq_t P = 1, Q = 2;
        unsigned qm1 = 0, qm2 = 1; /* q_{k-1}, q_{k-2} parities */
        while (true) {
            seq_t av = (P + s) / Q;
            unsigned q = (unsigned)(av & 1) * qm1 + qm2;
            q &= 1;
            qm2 = qm1; qm1 = q;
            P = av * Q - P;
            Q = (D - P * P) / Q;
            if (Q == 2) break;
        }
        return (qm1 & 1) ? (seq_t)2 : (seq_t)0;
    }
}
