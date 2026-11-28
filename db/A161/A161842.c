/*
 * A161842  Partial sums of A161841.
 * https://oeis.org/A161842
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n} A161841(k) = Sum_{i=1..n} floor(n/i) +
 *            floor(sqrt(n))
 * Range:     u8 n <= 58, u16 n <= 7238, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A161842_isqrt(idx_t n)
{
    idx_t lo = 0, hi = n;
    if (hi > 4294967295u) hi = 4294967295u;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo + 1) >> 1);
        if (mid * mid <= n) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t m = A161842_isqrt(n);
    seq_t s = 0;
    for (idx_t i = 1; i <= m; ++i)
        s += (seq_t)(n / i);
    /* D(n) = 2*s - m^2 */
    seq_t d = s + s - (seq_t)m * (seq_t)m;
    return d + (seq_t)m;
}
