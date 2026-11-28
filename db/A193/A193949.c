/*
 * A193949  Triangular array: the fusion of (p(n,x)) by (q(n,x)), where
 *          p(n,x)=sum{F(k+1)*x^(n-k) : 0<=k<=n}, where F=A000045 (Fibonacci
 *          numbers), and q(n,x)=sum{(k+1)(n+1)*x^(n-k) : 0<=k<=n}.
 * https://oeis.org/A193949
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Row r (r>=1), entry k (m=r-k): T(r,k) = Sum_{j=max(m,1)..r}
 *            F(j)*(j-m+1)*(j+1), F=A000045; row 0 = 1. a(n)=T(r,k), r(r+1)/2
 *            <= n < (r+1)(r+2)/2, k=n-r(r+1)/2
 * Range:     u8 n <= 19, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 0;
    /* find row r: r(r+1)/2 <= n */
    while (r < 4294967295u && (idx_t)(r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;
    if (r == 0)
        return (seq_t)1;
    idx_t m = r - k;
    seq_t f0 = 0, f1 = 1; /* f0 = F(j-1), f1 = F(j) */
    seq_t sum = 0;
    for (idx_t j = 1; j <= r; j++) {
        if (j >= m) {
            sum += f1 * (seq_t)(j - m + 1) * (seq_t)(j + 1);
        }
        seq_t t = f0 + f1;
        f0 = f1;
        f1 = t;
    }
    return sum;
}
