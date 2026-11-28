/*
 * A094957  Antidiagonal sums of array A094954.
 * https://oeis.org/A094957
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n-1} T(n+1-j, j+1), where T(k,1)=1, T(k,2)=k-1,
 *            T(k,m)=k*T(k,m-1)-T(k,m-2) (g.f. x(1-x)/(1-kx+x^2))
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A094957_T(idx_t k, idx_t n2)
{
    seq_t a0 = 1;
    if (n2 == 1) return a0;
    seq_t a1 = (seq_t)(k - 1);
    seq_t ks = (seq_t)k;
    for (idx_t i = 3; i <= n2; ++i)
    {
        seq_t a2 = ks * a1 - a0;
        a0 = a1;
        a1 = a2;
    }
    return a1;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    if (n == 0) return s;
    idx_t d = n - 1;
    for (idx_t j = 0; j <= d; ++j)
        s += A094957_T(d + 2 - j, j + 1);
    return s;
}
