/*
 * A183158  T(n,k) is the number of partial isometries of an n-chain of fix k
 *          (fix of alpha is the number of fixed points of alpha).
 * https://oeis.org/A183158
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,0)=A183159(n)=((51+(-1)^n)*2^n-40)/12-n*(n+3);
 *            T(n,1)=A061547(n+1) with
 *            A061547(0)=1,A061547(1)=0,A061547(2)=1,A061547(m)=4*A061547(m-2)+2;
 *            T(n,k)=binomial(n,k) for k>1; read by rows, row n has k=0..n
 * Range:     u8 n <= 5, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A183158_z(idx_t n)
{
    seq_t t = pow2(n);
    seq_t term = ((n & 1ULL) == 0) ? (seq_t)52 * t : (seq_t)50 * t;
    seq_t part1 = (term - (seq_t)40) / (seq_t)12;
    seq_t part2 = (seq_t)n * ((seq_t)n + (seq_t)3);
    return part1 - part2;
}

static seq_t A183158_d(idx_t m)
{
    if (m == 0) return (seq_t)1;
    if (m == 1) return (seq_t)0;
    seq_t v = (seq_t)(m & 1ULL ? 0 : 1);
    idx_t i = (m & 1ULL) ? 1 : 2;
    /* a(1)=0, a(2)=1; a(i)=4*a(i-2)+2 */
    for (i += 2; i <= m; i += 2) v = 4 * v + (seq_t)2;
    return v;
}

static seq_t A183158_c(idx_t n, idx_t k)
{
    if (k > n) return (seq_t)0;
    if (k > n - k) k = n - k;
    seq_t c = (seq_t)1;
    for (idx_t i = 0; i < k; i++) {
        c = c * (seq_t)(n - i) / (seq_t)(i + 1);
    }
    return c;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (k == 0) return A183158_z(r);
    if (k == 1) return A183158_d(r + 1);
    return A183158_c(r, k);
}
