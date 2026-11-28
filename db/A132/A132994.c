/*
 * A132994  Partial sums of A078930.
 * https://oeis.org/A132994
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{r>=1, s>=0, gcd(r,s)=1, r^2+s^2<=n} (r+s) *
 *            Sum_{g>=1} g*floor(n/(g*(r^2+s^2))); i.e. partial sums of
 *            A078930 via Gaussian-divisor counting
 * Range:     u8 n <= 13, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A132994_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (uint64_t r = 1; r * r <= n; ++r) {
        for (uint64_t s = 0; r * r + s * s <= n; ++s) {
            if (A132994_gcd(r, s) != 1) continue;
            uint64_t N = r * r + s * s;
            uint64_t m = n / N;
            seq_t inner = 0;
            for (uint64_t g = 1; g <= m; ++g) {
                inner += (seq_t)g * (seq_t)(m / g);
            }
            total += inner * (seq_t)(r + s);
        }
    }
    return total;
}
