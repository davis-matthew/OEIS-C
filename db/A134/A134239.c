/*
 * A134239  A127899(unsigned) * A007318.
 * https://oeis.org/A134239
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (n+1)*A029635(n,n-k) for n>0, T(0,0)=1; A029635(n,j) =
 *            C(n,j)+C(n-1,j-1) for j>0, A029635(n,0)=1; a(m)=T(r,k) with
 *            m=r(r+1)/2+k
 * Range:     u8 n <= 29, u16 n <= 110, u32 n <= 477, u64 n <= 1919,
 *            u128 n <= 7931, big any n
 * Validated: full, pass, 8001 terms through n = 8000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A134239_binom(idx_t n, idx_t k)
{
    if (k > n) return (seq_t)0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i) {
        res = res * (seq_t)(n - k + i) / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        ++r;
        start += r;
    }
    idx_t k = n - start;
    if (r == 0) return (seq_t)1;
    idx_t j = r - k;
    seq_t v;
    if (j == 0) v = 1;
    else v = A134239_binom(r, j) + A134239_binom(r - 1, j - 1);
    return (seq_t)(r + 1) * v;
}
