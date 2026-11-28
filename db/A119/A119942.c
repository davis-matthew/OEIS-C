/*
 * A119942  Third column (n=3) of triangle A119937.
 * https://oeis.org/A119942
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(m) = A119937(m,3) = ((m^2-9)*L)/(9*m^2), m >= 4, where L =
 *            lcm_{k=1..m-1} of the reduced denominators of
 *            (m^2-k^2)/(m^2*k^2)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 21 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    seq_t m2 = (seq_t)n * (seq_t)n;
    seq_t L = 1;
    for (idx_t k = 1; k < n; ++k) {
        seq_t k2 = (seq_t)k * (seq_t)k;
        seq_t base = m2 * k2;
        seq_t num = m2 - k2;
        seq_t g = gcd(base, num);
        seq_t denom = base / g;
        seq_t g2 = gcd(L, denom);
        L = (L / g2) * denom;
    }
    seq_t base = m2 * 9;
    seq_t num = m2 - 9;
    seq_t g1 = gcd(num, base);
    seq_t num_red = num / g1;
    seq_t base_red = base / g1;
    seq_t g2 = gcd(L, base_red);
    L = L / g2;
    base_red = base_red / g2;
    return (num_red * L) / base_red;
}
