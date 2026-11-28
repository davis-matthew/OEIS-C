/*
 * A347754  a(n) = sqrt(A347594(n-1)^2 + n^2 + A347594(n)).
 * https://oeis.org/A347754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(b(n-1)^2 + n^2)) + 1, where b = A347594, b(0)
 *            = 1, b(n) = (floor(sqrt(b(n-1)^2+n^2))+1)^2 - b(n-1)^2 - n^2
 * Range:     u8 n <= 5, u16 n <= 30, u32 n <= 405, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A347754_isqrt(seq_t t, seq_t hi)
{
    seq_t lo = 0;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= t) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t prev = 1;
    seq_t m = 0;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t ii = (seq_t)i;
        seq_t t = prev * prev + ii * ii;
        seq_t q = A347754_isqrt(t, prev + ii);
        m = q + 1;
        prev = m * m - t;
    }
    return m;
}
