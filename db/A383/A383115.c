/*
 * A383115  a(n) is the number of values m that satisfy floor(sqrt(m)) = n and
 *          A381054(m) = 1.
 * https://oeis.org/A383115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = |{m : n^2 <= m <= n^2+2n, C(m)=1}|, C(m) =
 *            floor(sqrt(A033677(m))) - floor(sqrt(A033676(m))); computed by
 *            direct search over the block
 * Range:     u8 n <= 14, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* SHARED_HELPER: floor square root via Newton iteration */
static seq_t A383115_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = x;
    seq_t y = (r + 1) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t count = 0;
    seq_t lo = N * N;
    seq_t hi = N * N + 2 * N;
    for (seq_t m = lo; m <= hi; ++m) {
        /* largest divisor d of m with d <= floor(sqrt(m)) = N */
        seq_t d = N;
        while (d > 1 && m % d != 0) --d;
        seq_t big = m / d;
        if (A383115_isqrt(big) - A383115_isqrt(d) == 1) ++count;
    }
    return count;
}
