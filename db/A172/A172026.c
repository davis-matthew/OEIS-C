/*
 * A172026  Riordan array (f(x^2), x*f(x^2)) where f(x) is the g.f. of
 *          A001764.
 * https://oeis.org/A172026
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 0 if n-k is odd; else with m=(n-k)/2, T(n,k) =
 *            (k+1)/(2m+k+1) * binomial(3m+k, m) = [x^m] f(x)^(k+1), f = g.f.
 *            of A001764. Triangle read by rows, a(n) = T(r,k) with n =
 *            r(r+1)/2 + k
 * Range:     u8 n <= 35, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t d = r - k;
    if (d & 1) return (seq_t)0;
    idx_t m = d / 2;
    seq_t res = 1;
    idx_t i;
    for (i = 1; i <= m; i++) {
        res = res * (seq_t)(2 * m + k + i) / (seq_t)i;
    }
    res = res * (seq_t)(k + 1) / (seq_t)(2 * m + k + 1);
    return res;
}
