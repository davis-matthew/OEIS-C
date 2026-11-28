/*
 * A190249  Positions of 0 in A190248.
 * https://oeis.org/A190249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190248(m) = 0, i.e. frac(m*phi) < 1/4,
 *            phi = (1+sqrt(5))/2; found by exact integer scan using
 *            floor(k*phi) = (k+isqrt(5k^2))/2
 * Range:     u8 none, u16 n <= 7, u32 n <= 1832, u64 n <= 2700,
 *            u128 n <= 2700, big any n
 * Validated: full, pass, 2700 terms through n = 2700 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190249_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = 1;
    seq_t t = x;
    while (t > 3) { t >>= 2; r <<= 1; }
    r = (r << 1) + 1; /* upper bound >= sqrt(x) */
    for (;;) {
        seq_t y = (r + x / r) / 2;
        if (y >= r) break;
        r = y;
    }
    return r;
}

static seq_t A190249_fphi(seq_t k)
{
    seq_t sq = A190249_isqrt(k * k * 5);
    return (k + sq) / 2;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t m = 0;
    seq_t target = (seq_t)n;
    while (count < target) {
        m++;
        seq_t f1 = A190249_fphi(m);
        seq_t f4 = A190249_fphi(m * 4);
        if (f4 == f1 * 4) count++;
    }
    return m;
}
