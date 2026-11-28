/*
 * A137422  Triangle T(n,k) = A053120(n-1,k) + A053120(n-1,k-1), read by rows.
 * https://oeis.org/A137422
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A053120(n-1,k) + A053120(n-1,k-1), with T(0,0)=0; a(n)
 *            is the triangle read by rows
 * Range:     i8 n <= 48, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A137422_cheb(idx_t n, idx_t m)
{
    if (m > n) return 0;
    if ((n + m) & 1) return 0;
    if (m == 0) {
        if (n & 1) return 0;
        return ((n / 2) & 1) ? (seq_t)-1 : (seq_t)1;
    }
    idx_t half = (n + m) / 2;
    idx_t k = half - 1;
    idx_t r = m - 1;
    if (r > k - r) r = k - r;
    seq_t binom = 1;
    for (idx_t i = 1; i <= r; ++i) {
        binom = binom * (seq_t)(k - r + i) / (seq_t)i;
    }
    seq_t t = binom * (seq_t)n / (seq_t)m;
    for (idx_t i = 1; i < m; ++i) t *= 2;
    if ((half + m) & 1) t = -t;
    return t;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;
    if (r == 0) return 0;
    seq_t v = A137422_cheb(r - 1, c);
    if (c > 0) v += A137422_cheb(r - 1, c - 1);
    return v;
}
