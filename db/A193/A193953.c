/*
 * A193953  Triangular array: the fusion of (p(n,x)) by (q(n,x)), where
 *          p(n,x)=sum{F(k+1)*x^(n-k) : 0<=k<=n}, where F=A000045 (Fibonacci
 *          numbers), and q(n,x)=x*q(n-1,x)+n+1, n>=0.
 * https://oeis.org/A193953
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=max(1,n-k)..n} F(j)*(j-n+k+1) for n>=1,
 *            T(0,0)=1; F=A000045; a(n) is the triangle read by rows
 * Range:     u8 n <= 41, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t c = n - r * (r + 1) / 2;
    if (r == 0)
        return (seq_t)1;
    idx_t lo = (r > c) ? (r - c) : 0;
    if (lo < 1)
        lo = 1;
    seq_t x = 0, y = 1; /* F(0), F(1) */
    seq_t sum = 0;
    for (idx_t j = 1; j <= r; j++) {
        /* x = F(j-1), y = F(j) */
        if (j >= lo)
            sum += y * (seq_t)(j + c + 1 - r);
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return sum;
}
