/*
 * A097872  Numerator of J(n) = A000356(n)/A000309(n) (average number of
 *          4-colorings of rank 0 in a rooted nonseparable map which is
 *          trivalent and has 2n nodes).
 * https://oeis.org/A097872
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of J(n) = A000356(n)/A000309(n) in lowest
 *            terms; J(1) = 1, J(n) = J(n-1) * 4*(2n-1)*(2n+1)^2 /
 *            (3*(n+2)*(3n-1)*(3n-2))
 * Range:     u8 n <= 1, u16 n <= 6, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n) {
    seq_t N = 1, D = 1;
    for (idx_t i = 2; i <= n; i++) {
        seq_t k = (seq_t)i;
        seq_t p = (seq_t)4 * (2 * k - 1) * (2 * k + 1) * (2 * k + 1);
        seq_t q = (seq_t)3 * (k + 2) * (3 * k - 1) * (3 * k - 2);
        seq_t g = gcd(p, q);
        p /= g;
        q /= g;
        g = gcd(N, q);
        N /= g;
        q /= g;
        g = gcd(p, D);
        p /= g;
        D /= g;
        N *= p;
        D *= q;
    }
    return N;
}
