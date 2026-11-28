/*
 * A193919  Triangular array: the fusion of (p(n,x)) by (q(n,x)), where
 *          p(n,x)=sum{F(k+1)*x^(n-k) : 0<=k<=n}, where F=A000045 (Fibonacci
 *          numbers), and q(n,x)=(x+1)^n.
 * https://oeis.org/A193919
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row r (r>=1) is the coefficient list, highest power first, of
 *            sum_{m=0..r} F(m)*(x+1)^m; so T(r,k) = Sum_{m=r-k..r}
 *            F(m)*binomial(m,r-k), F=A000045; T(0,0)=1. a(n)=T(r,k) with
 *            n=r(r+1)/2+k
 * Range:     u8 n <= 29, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/binomial.h"

static seq_t A193919_fib(idx_t n)
{
    seq_t x = 0, y = 1;
    idx_t i;
    for (i = 0; i < n; i++) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n > r) {          /* subtract row lengths 1,2,3,... */
        r++;
        n -= r;
    }
    idx_t k = n;
    if (r == 0)
        return (seq_t)1;

    idx_t j = r - k;         /* power of x */
    seq_t f = A193919_fib(j);
    seq_t f1 = A193919_fib(j + 1);
    seq_t sum = 0;
    idx_t m;
    for (m = j; m <= r; m++) {
        sum += f * binomial(m, j);
        seq_t t = f + f1;
        f = f1;
        f1 = t;
    }
    return sum;
}
