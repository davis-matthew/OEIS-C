/*
 * A172972  Subtraction triangle based on A029826:
 *          c(n)=Product[A029826(i),{i,0,n)];t(n,m)=c(n)-c(m)-c(n-m).
 * https://oeis.org/A172972
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, uned
 * Formula:   t(n,m) = c(n) - c(m) - c(n-m), 0<=m<=n, read by rows; c(n) =
 *            Product_{i=0..n-1} A029826(i), with c(0)=1, c(1)=1, c(2)=-1,
 *            c(3)=-1 and c(n)=0 for n>=4 because A029826(3)=0
 * Range:     i8 n <= 65, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A172972_c(idx_t n)
{
    static const int tab[4] = {1, 1, -1, -1};
    return n >= 4 ? 0 : tab[n];
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    /* find row r such that r(r+1)/2 <= n < (r+1)(r+2)/2 */
    while (n >= r + 1) {
        n -= r + 1;
        r++;
    }
    idx_t m = n;
    int v = A172972_c(r) - A172972_c(m) - A172972_c(r - m);
    return (seq_t)v;
}
