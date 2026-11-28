/*
 * A382492  a(n) is the least number that has exactly n 3-smooth divisors.
 * https://oeis.org/A382492
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Min_{d|n} 2^(d-1) * 3^(n/d-1); the minimizing d is found by comparing logarithms
 *            (2^a 3^b = 2^c 3^d only for equal exponents), then the value is a product
 * Range:     u8 n <= 10, u16 n <= 16, u32 n <= 36, u64 n <= 66, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 3322 terms through n = 3322 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, bd = 1;
    double bl = INFINITY;
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        double l = (double)(d - 1) * log(2.0) + (double)(N / d - 1) * log(3.0);
        if (l < bl) { bl = l; bd = d; }
    }
    seq_t r = 1;
    for (uint64_t i = 1; i < bd; i++) r *= 2;
    for (uint64_t i = 1; i < N / bd; i++) r *= 3;
    return r;
}
