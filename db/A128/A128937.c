/*
 * A128937  Triangle formed by reading A039598 mod 2.
 * https://oeis.org/A128937
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   a(n) = T(r,k) mod 2 with n = r(r+1)/2 + k, 0<=k<=r, where T(r,k)
 *            = C(2r+1,r-k) - C(2r+1,r-k-1) (A039598); C(N,j) is odd iff (j &
 *            N) == j
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A128937_odd_binom(idx_t N, idx_t j)
{
    return (j & N) == j;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;
    idx_t N = 2 * r + 1;
    idx_t j = r - k;
    int p = A128937_odd_binom(N, j);
    if (j >= 1)
        p ^= A128937_odd_binom(N, j - 1);
    return (seq_t)p;
}
