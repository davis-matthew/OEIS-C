/*
 * A091402  Erroneous version of A091401.
 * https://oeis.org/A091402
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   finite list, the genus-zero levels of Gamma_0(m) (A091401) with
 *            the erroneous omission of 18; found by search over m <= 25 using
 *            12 + psi(m) - 3*e2 - 4*e3 - 6*cusps = 0
 * Range:     i8 n <= 14, i16 n <= 14, i32 n <= 14, i64 n <= 14, i128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A091402_gcd(int a, int b)
{
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

static int A091402_phi(int k)
{
    int r = k;
    for (int p = 2; p * p <= k; ++p) {
        if (k % p == 0) {
            while (k % p == 0) k /= p;
            r -= r / p;
        }
    }
    if (k > 1) r -= r / k;
    return r;
}

static bool A091402_genus_zero(int m)
{
    int mu = m, e2 = 1, e3 = 1, cusps = 0;
    int t = m;
    if (m % 4 == 0) e2 = 0;
    if (m % 9 == 0) e3 = 0;
    for (int p = 2; p <= t; ++p) {
        if (t % p == 0) {
            while (t % p == 0) t /= p;
            mu = mu / p * (p + 1);
            if (p != 2) { if (p % 4 == 1) e2 *= 2; else e2 = 0; }
            if (p != 3) { if (p % 3 == 1) e3 *= 2; else e3 = 0; }
        }
    }
    for (int d = 1; d <= m; ++d)
        if (m % d == 0) cusps += A091402_phi(A091402_gcd(d, m / d));
    return 12 + mu - 3 * e2 - 4 * e3 - 6 * cusps == 0;
}

seq_t a(idx_t n)
{
    if (n == 0 || n > 14) return (seq_t)0;
    idx_t count = 0;
    for (int m = 1; m <= 25; ++m) {
        if (m == 18) continue; /* the error in this version */
        if (A091402_genus_zero(m)) {
            ++count;
            if (count == n) return (seq_t)m;
        }
    }
    return (seq_t)0;
}
