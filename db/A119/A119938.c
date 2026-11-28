/*
 * A119938  Row sums of triangle A119937.
 * https://oeis.org/A119938
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = L * Sum_{k=1..n-1} (n^2-k^2)/(n^2*k^2), where L = lcm of
 *            the reduced denominators of (n^2-k^2)/(n^2*k^2), k=1..n-1 (row
 *            sums of A119937)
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
    for (idx_t k = 1; k < n; ++k) {
        seq_t k2 = (seq_t)k * (seq_t)k;
        seq_t base = m2 * k2;
        seq_t num = m2 - k2;
        seq_t g = gcd(base, num);
        seq_t denom = base / g;
        seq_t g2 = gcd(L, denom);
        L = (L / g2) * denom;
    }
    seq_t sum = 0;
    for (idx_t k = 1; k < n; ++k) {
        seq_t k2 = (seq_t)k * (seq_t)k;
        seq_t base = m2 * k2;
        seq_t num = m2 - k2;
        seq_t g = gcd(base, num);
        seq_t denom = base / g;
        sum += (num / g) * (L / denom);
    }
    return sum;
}
