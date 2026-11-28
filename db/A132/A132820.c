/*
 * A132820  Row sums of triangle A132819.
 * https://oeis.org/A132820
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} N(n,k)*k*(k+1)/2, where N(n,k) =
 *            C(n-1,k-1)*C(n,k-1)/k is the Narayana triangle A001263
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;

    seq_t nn = (seq_t)n;
    seq_t N = 1;          /* N(n,1) */
    seq_t sum = 0;
    idx_t k;

    for (k = 1; k <= n; k++) {
        seq_t kk = (seq_t)k;
        sum += N * (kk * (kk + 1) / 2);
        if (k < n) {
            /* N(n,k+1) = N(n,k)*(n-k)*(n-k+1) / (k*(k+1)) */
            N = N * (nn - kk) * (nn - kk + 1) / (kk * (kk + 1));
        }
    }
    return sum;
}
