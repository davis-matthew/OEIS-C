/*
 * A194176  Partial sums of A194175.
 * https://oeis.org/A194176
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A194175(m), where A194175(m) =
 *            floor(sqrt(7)*m*(m+1)/2) - Sum_{k=1..m} floor(k*sqrt(7));
 *            computed as a(n) = Sum_{m=1..n} floor(sqrt(7*T(m)^2)) -
 *            Sum_{k=1..n} (n-k+1)*floor(sqrt(7*k^2)), T(m) = m*(m+1)/2
 * Range:     u8 n <= 3, u16 n <= 13, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194176_isqrt(seq_t x)
{
    seq_t res = 0, bit = 1;
    if (x == 0)
        return 0;
    while (bit <= (x >> 2))
        bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    seq_t tops = 0;
    seq_t subs = 0;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t M = (seq_t)m;
        seq_t T = M * (M + 1) / 2;
        tops += A194176_isqrt((seq_t)7 * T * T);
        seq_t w = (seq_t)(n - m + 1);
        subs += w * A194176_isqrt((seq_t)7 * M * M);
    }
    return tops - subs;
}
