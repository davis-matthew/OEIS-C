/*
 * A147310  Irregular triangle read by rows, for even columns: T(n, 2*k) =
 *          (-1)^k*A152198(n, k) and odd columns T(n, 2*k+1) = 0.
 * https://oeis.org/A147310
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabf, sign, easy, less
 * Formula:   row m uses Pascal row r = floor(m/2); T(m,2k) =
 *            (-1)^k*binomial(r,k), T(m,2k+1) = 0; rows have length 2r+1 and
 *            start at 2r^2 (m=2r) or 2r^2+2r+1 (m=2r+1)
 * Range:     i8 n <= 84, i16 n <= 84, i32 n <= 84, i64 n <= 84, i128 n <= 84,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A147310_binom(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i) {
        res = res * (seq_t)(n - k + i) / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (2 * (r + 1) * (r + 1) <= n) r++;
    idx_t off = n - 2 * r * r;
    if (off >= 2 * r + 1) off -= 2 * r + 1;
    if (off & 1) return 0;
    idx_t k = off / 2;
    seq_t v = A147310_binom(r, k);
    return (k & 1) ? -v : v;
}
