/*
 * A326072  a(n) = 0 if sign(A325977(n)) = sign(A325978(n)), otherwise a(n) =
 *          1.
 * https://oeis.org/A326072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0 if sign(A325977(n)) = sign(A325978(n)), else 1, where
 *            A325977 = (usigma+rad)/2 - n and A325978 = n - sigma +
 *            (usigma+rad)/2, with sigma = sum of divisors, usigma =
 *            prod(1+p^e), rad = prod(1+p)
 * Range:     u8 n <= 41, u16 n <= 8609, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t sig = 1, usig = 1, rad = 1;
    idx_t t = n;
    idx_t d;
    for (d = 2; d <= t / d; d++) {
        if (t % d == 0) {
            seq_t p = (seq_t)d, pw = 1, s = 1;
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
    seq_t S = usig + rad;          /* 2*H */
    seq_t n2 = (seq_t)2 * (seq_t)n;
    int s1 = (S > n2) ? 1 : ((S < n2) ? -1 : 0);
    seq_t L = n2 + S;
    seq_t R = (seq_t)2 * sig;
    int s2 = (L > R) ? 1 : ((L < R) ? -1 : 0);
    return (s1 == s2) ? 0 : 1;
}
