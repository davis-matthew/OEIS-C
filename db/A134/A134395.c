/*
 * A134395  A007318 * A077028.
 * https://oeis.org/A134395
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} binomial(n,j)*(k*(j-k)+1), i.e. A007318 *
 *            A077028 as lower triangular matrices; a(m) = T(r,k) with m =
 *            r*(r+1)/2 + k, 0 <= k <= r
 * Range:     u8 n <= 28, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t r = 0;
    /* find row r: largest r with r(r+1)/2 <= n */
    {
        idx_t lo = 0, hi = 1;
        while (hi < 4294967296ULL && hi * (hi + 1) / 2 <= n) hi <<= 1;
        while (lo + 1 < hi) {
            idx_t mid = lo + (hi - lo) / 2;
            if (mid * (mid + 1) / 2 <= n) lo = mid; else hi = mid;
        }
        r = lo;
    }
    idx_t k = n - r * (r + 1) / 2;

    seq_t c = 1;      /* C(r, j) */
    seq_t sum = 0;
    for (idx_t j = 0; j <= r; j++) {
        if (j >= k) {
            sum += c * ((seq_t)k * (seq_t)(j - k) + 1);
        }
        if (j < r) {
            c = c * (seq_t)(r - j) / (seq_t)(j + 1);
        }
    }
    return sum;
}
