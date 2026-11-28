/*
 * A137307  Triangle reads by rows: T(n,k) = A053120(2*n-1, k) + A053120(2*n,
 *          k) for 0 <= k < 2*n.
 * https://oeis.org/A137307
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabf, sign, less
 * Formula:   a(n) = T(r,k) with r = floor(sqrt(n)), k = n - r^2, where T(r,k)
 *            = A053120(2r-1,k) + A053120(2r,k) (Chebyshev T coefficients,
 *            increasing powers); row r starts at index r^2 and has 2r+1
 *            entries
 * Range:     i8 n <= 19, i16 n <= 53, i32 n <= 53, i64 n <= 53, i128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A137307_cheb(idx_t m, idx_t k)
{
    if (m < k) return 0;
    if ((m + k) & 1) return 0;
    if (k == 0) {
        return (((m / 2) & 1) ? (seq_t)-1 : (seq_t)1);
    }
    idx_t half = (m + k) / 2;
    idx_t top = half - 1;
    idx_t low = k - 1;
    seq_t binom = 1;
    for (idx_t i = 1; i <= low; ++i) {
        binom = binom * (seq_t)(top - low + i) / (seq_t)i;
    }
    seq_t t = binom * (seq_t)m / (seq_t)k;
    for (idx_t i = 1; i < k; ++i) t *= 2;
    if (((half + k) & 1) != 0) t = -t;
    return t;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 1) <= n) r++;
    idx_t k = n - r * r;
    if (r == 0) return 1;
    return A137307_cheb(2 * r - 1, k) + A137307_cheb(2 * r, k);
}
