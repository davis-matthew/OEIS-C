/*
 * A157031  Triangle A054521 * A157019, where A054521 = an infinite lower
 *          triangular matrix and A157019 = a vector [1, 2, 2, 4, 2, 8, 2, 10,
 *          8, ...].
 * https://oeis.org/A157031
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n, gcd(n,k)=1} A157019(k), where A157019(m) =
 *            Sum_{d|m} binomial(m/d+d-2, d-1)
 * Range:     u8 n <= 22, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A157019_a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d != 0) continue;
        idx_t d2 = n / d;
        sum += binomial(d2 + d - 2, d - 1);
        if (d2 != d) {
            sum += binomial(d + d2 - 2, d2 - 1);
        }
    }
    return sum;
}

static idx_t A157031_gcd(idx_t x, idx_t y)
{
    while (y) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t k = 1; k <= n; ++k) {
        if (A157031_gcd(n, k) == 1) {
            s += A157019_a(k);
        }
    }
    return s;
}
