/*
 * A166494  Irregular triangle T(n,k) = greatest common divisor of n-th row
 *          terms of A143753.
 * https://oeis.org/A166494
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf, easy
 * Formula:   T(n,k) = A022998(n+2); a(n) = r+2 if r odd, else 2*(r+2), where
 *            r is the row containing position n (row r has ceil(r/2) terms)
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A166494_isqrt(idx_t n) {
    idx_t lo = 0, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= n / mid) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    idx_t m = A166494_isqrt(n);
    unsigned __int128 mm = (unsigned __int128)m * m;
    idx_t r;
    if (mm >= n) r = 2 * m - 1;
    else if (mm + m >= n) r = 2 * m;
    else r = 2 * m + 1;
    seq_t v = (seq_t)r + 2;
    if ((r & 1) == 0) v *= (seq_t)2;
    return v;
}
