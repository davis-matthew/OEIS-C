/*
 * A325975  a(n) = gcd(A325977(n), A325978(n)).
 * https://oeis.org/A325975
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A325977(n), A325978(n)), with A325977 =
 *            (usigma+rad)/2 - n, A325978 = n - sigma + (usigma+rad)/2 (gcd of
 *            magnitudes)
 * Range:     u8 n <= 101, u16 n <= 17429, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A325975_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t sig = 1, usig = 1, rad = 1;
    idx_t t = n;
    for (idx_t d = 2; d <= t / d; d += (d == 2 ? 1 : 2)) {
        if (t % d == 0) {
            seq_t p = (seq_t)d;
            seq_t pw = 1, s = 1;
            while (t % d == 0) {
                t /= d;
                pw *= p;
                s += pw;
            }
            sig *= s;
            usig *= (pw + 1);
            rad *= (p + 1);
        }
    }
    if (t > 1) {
        seq_t p = (seq_t)t;
        sig *= (p + 1);
        usig *= (p + 1);
        rad *= (p + 1);
    }
    seq_t nn = (seq_t)n;
    seq_t h = (usig + rad) / 2;
    seq_t A = (h >= nn) ? (h - nn) : (nn - h);
    seq_t T = nn + h;
    seq_t B = (T >= sig) ? (T - sig) : (sig - T);
    return A325975_gcd(A, B);
}
