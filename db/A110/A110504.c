/*
 * A110504  Triangle, read by rows, which equals the matrix logarithm of the
 *          triangle A110503.
 * https://oeis.org/A110504
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = (-1)^k * B(n-k) for 0<=k<=n, read by rows, where B =
 *            A110505: 4*B(m) = 2*(2*m-1)*B(m-1) + (m-2)*(m+1)*B(m-2) -
 *            (m-3)*(m-2)*m*B(m-3) for m>=4, B(0)=0, B(1)=1, B(2)=3, B(3)=7
 * Range:     i8 n <= 14, i16 n <= 35, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A110504_B(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)3;
    if (n == 3) return (seq_t)7;

    seq_t a_m3 = (seq_t)1;
    seq_t a_m2 = (seq_t)3;
    seq_t a_m1 = (seq_t)7;

    for (idx_t i = 4; i <= n; ++i) {
        seq_t s = (seq_t)i;
        seq_t term1 = ((seq_t)2 * ((seq_t)2 * s - (seq_t)1)) * a_m1;
        seq_t term2 = ((s - (seq_t)2) * (s + (seq_t)1)) * a_m2;
        seq_t term3 = ((s - (seq_t)3) * (s - (seq_t)2) * s) * a_m3;
        seq_t num = term1 + term2;
        num -= term3;
        seq_t next = num / (seq_t)4;
        a_m3 = a_m2;
        a_m2 = a_m1;
        a_m1 = next;
    }
    return a_m1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t start = r * (r + 1) / 2;
    idx_t c = n - start;
    idx_t m = r - c;

    seq_t v = A110504_B(m);
    if (c & 1)
        v = -v;
    return v;
}
