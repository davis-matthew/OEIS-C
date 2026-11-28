/*
 * A144448  First bisection of A061039.
 * https://oeis.org/A144448
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A061039(2*n+1) = (m^2 - 9)/gcd(m^2 - 9, 9*m^2) with m =
 *            2*n+1
 * Range:     u8 n <= 2, u16 n <= 42, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n <= 1) return 0;
    seq_t m = (seq_t)2 * (seq_t)n + 1;
    seq_t msq = m * m;
    seq_t num = msq - 9;
    seq_t den = (seq_t)9 * msq;
    seq_t g = gcd(num, den);
    return num / g;
}
