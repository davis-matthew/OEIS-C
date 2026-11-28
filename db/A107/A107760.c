/*
 * A107760  Expansion of eta(q^3) * eta(q^2)^6 / (eta(q)^3 * eta(q^6)^2) in
 *          powers of q.
 * https://oeis.org/A107760
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 1; a(n) = 3 (number of divisors d = 1 (mod 6) - number of
 *            divisors d = 5 (mod 6)), the Moebius transform being the period-6
 *            sequence [3, 0, 0, 0, -3, 0] (Somos)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old multiplicative code stepped through 6k-1, 6k+1 together and got
   the exponents wrong when both appear (a(175) = a(5^2 * 7) = 6, not 12). */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, d;
    int64_t c = 0;
    if (n == 0) return (seq_t)1;
    for (d = 1; d <= m / d; d++)
        if (m % d == 0) {
            uint64_t e = m / d;
            c += (d % 6 == 1) - (d % 6 == 5);
            if (e != d) c += (e % 6 == 1) - (e % 6 == 5);
        }
    return (seq_t)(3 * c);
}
