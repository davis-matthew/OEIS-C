/*
 * A133545  (A000012 * A007318 - A007318 * A000012) - A000012.
 * https://oeis.org/A133545
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} C(n,j) + C(n+1,k+1) - 1, 0 <= k <= n (rows
 *            from n=0); a(m) = T(r,k) with m-1 = r*(r+1)/2 + k
 * Range:     u8 n <= 36, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A133545_binom(idx_t n, idx_t k)
{
    if (k > n) return (seq_t)0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 0; i < k; i++) {
        res = res * (seq_t)(n - i) / (seq_t)(i + 1);
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) r++;
    idx_t k = m - r * (r + 1) / 2;

    seq_t c = A133545_binom(r, k);
    seq_t sum = c;
    for (idx_t j = k; j < r; j++) {
        c = c * (seq_t)(r - j) / (seq_t)(j + 1);
        sum += c;
    }
    return sum + A133545_binom(r + 1, k + 1) - 1;
}
