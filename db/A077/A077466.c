/*
 * A077466  a(n) = A006046(A077465(n)).
 * https://oeis.org/A077466
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006046(A077465(n)); A077465: a(1)=1, a(2)=3, a(n+1) =
 *            2*a(n)+s, s=+-1 chosen by Harborth's recurrence (minimising
 *            A006046(m)/m^theta, theta=log(3)/log(2));
 *            A006046(2k)=3*A006046(k),
 *            A006046(2k+1)=2*A006046(k)+A006046(k+1), A006046(0)=0,
 *            A006046(1)=1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 20, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <math.h>

/* A006046(m) by processing bits of m from the top, keeping (f(k), f(k+1)) */
static seq_t A006046_fast(seq_t m) {
    unsigned char bits[136];
    int nb = 0;
    while (m > 0 && nb < 130) {
        bits[nb++] = (unsigned char)(m % 2);
        m = m / 2;
    }
    seq_t f0 = 0, f1 = 1;
    for (int i = nb - 1; i >= 0; i--) {
        seq_t g0, g1;
        if (bits[i]) {
            g0 = 2 * f0 + f1;
            g1 = 3 * f1;
        } else {
            g0 = 3 * f0;
            g1 = 2 * f0 + f1;
        }
        f0 = g0;
        f1 = g1;
    }
    return f0;
}

/* A077465(n) */
static seq_t A077465_term(idx_t n) {
    if (n <= 1) return 1;
    if (n == 2) return 3;
    seq_t prev = 3;
    long double lo = 3.0L, mid = 5.0L, hi = 9.0L, mm = 3.0L;
    long double theta = logl(3.0L) / logl(2.0L);
    for (idx_t i = 3; i <= n; i++) {
        long double c = 2.0L * mm;
        long double Ap = 2.0L * mid + hi;
        long double Am = 2.0L * lo + mid;
        long double diff = log1pl((Ap - Am) / Am) - theta * log1pl(2.0L / (c - 1.0L));
        if (diff < 0.0L) {
            prev = 2 * prev + 1;
            long double nl = 3.0L * mid, nm = Ap, nh = 3.0L * hi;
            lo = nl; mid = nm; hi = nh;
            mm = c + 1.0L;
        } else {
            prev = 2 * prev - 1;
            long double nl = 3.0L * lo, nm = Am, nh = 3.0L * mid;
            lo = nl; mid = nm; hi = nh;
            mm = c - 1.0L;
        }
    }
    return prev;
}

seq_t a(idx_t n) {
    return A006046_fast(A077465_term(n));
}
