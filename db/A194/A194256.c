/*
 * A194256  Partial sums of A194255.
 * https://oeis.org/A194256
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A194255(m), where A194255(m) = m +
 *            Sum_{k=1..m} floor(2*sqrt(3)*k) - ceil(sqrt(3)*m*(m+1)), all
 *            computed with integer square roots
 * Range:     u8 n <= 2, u16 n <= 11, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A194256_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    seq_t S = 0;
    for (idx_t k = 1; k <= n; ++k)
    {
        seq_t kk = (seq_t)k;
        S += A194256_isqrt(kk * kk * 12);
        seq_t t = kk * (kk + 1);
        seq_t X = t * t * 3;
        seq_t y = A194256_isqrt(X);
        seq_t c = (y * y == X) ? y : y + 1;
        total += kk + S - c;
    }
    return total;
}
