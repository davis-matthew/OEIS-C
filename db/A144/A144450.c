/*
 * A144450  Second bisection of A061039.
 * https://oeis.org/A144450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A061039(2*n+2) = numerator of 1/9 - 1/m^2 with m = 2n+2,
 *            i.e. (m^2-9)/gcd(m^2-9, 9*m^2)
 * Range:     u8 n <= 8, u16 n <= 128, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = (seq_t)2 * (seq_t)n + 2;
    if (m % 3 != 0) {
        return m * m - 9;
    }
    seq_t k = m / 3;
    seq_t num = k * k - 1;
    seq_t g;
    if (num % 9 == 0) g = 9;
    else if (num % 3 == 0) g = 3;
    else g = 1;
    return num / g;
}
