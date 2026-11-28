/*
 * A084399  Duplicate of A067057.
 * https://oeis.org/A084399
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 2^(n-2) * s(n+1, n-1), s = unsigned Stirling numbers of
 *            the first kind; s(N,N-2) = s(N-1,N-3) + (N-1)*C(N-1,2), s(3,1) =
 *            2; a(1) = 0
 * Range:     i8 n <= 3, i16 n <= 7, i32 n <= 13, i64 n <= 13, i128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1) return 0;
    seq_t s = 2; /* s(3,1) */
    for (idx_t N = 4; N <= n + 1; ++N) {
        seq_t m = (seq_t)N - 1;
        s += m * (m * (m - 1) / 2);
    }
    for (idx_t i = 2; i < n; ++i) s *= 2;
    return s;
}
