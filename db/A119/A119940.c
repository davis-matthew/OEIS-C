/*
 * A119940  First column (n=1) of triangle A119937.
 * https://oeis.org/A119940
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(m) = A119937(m,1) = (m^2-1)*L/m^2, L = lcm_{k=1..m-1} of the
 *            reduced denominators of (m^2-k^2)/(m^2*k^2)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 20 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    seq_t m2 = (seq_t)n * (seq_t)n;
    seq_t L = 1;
    for (idx_t kk = 1; kk < n; ++kk) {
        seq_t k2 = (seq_t)kk * (seq_t)kk;
        seq_t base = m2 * k2;
        seq_t num = m2 - k2;
        seq_t g = gcd(base, num);
        seq_t denom = base / g;
        seq_t g2 = gcd(L, denom);
        L = (L / g2) * denom;
    }
    seq_t num = m2 - 1;
    seq_t base = m2;
    seq_t g1 = gcd(num, base);
    seq_t num_red = num / g1;
    seq_t base_red = base / g1;
    seq_t g2 = gcd(L, base_red);
    L = L / g2;
    base_red = base_red / g2;
    return (num_red * L) / base_red;
}
