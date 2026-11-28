/*
 * A118980  Triangle read by rows: rows = inverse binomial transforms of
 *          columns of A309220.
 * https://oeis.org/A118980
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{m=0..k} (-1)^(k-m)*binomial(k,m)*A(m+1,r), 0 <= k
 *            < r, i.e. row r is the inverse binomial transform of column r of
 *            the array A309220, where A(i,1) = 1, A(i,2) = i+1, A(i,3) =
 *            i^2+2i+3, A(i,j) = (i+1)*A(i,j-1) + A(i,j-2) for j >= 4; a(n) =
 *            T(r,k) with n = r(r-1)/2 + k + 1
 * Range:     u8 n <= 16, u16 n <= 38, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A118980_arr(idx_t i, idx_t j)
{
    seq_t ii = (seq_t)i;
    if (j == 1) return (seq_t)1;
    if (j == 2) return ii + (seq_t)1;
    seq_t p2 = ii + (seq_t)1;                          /* A(i,2) */
    seq_t p1 = ii * ii + (seq_t)2 * ii + (seq_t)3;     /* A(i,3) */
    for (idx_t t = 4; t <= j; ++t) {
        seq_t c = (ii + (seq_t)1) * p1 + p2;
        p2 = p1;
        p1 = c;
    }
    return p1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - r * (r - 1) / 2 - 1;

    seq_t *f = mem_new(seq_t, (size_t)k + 1);
    for (idx_t m = 0; m <= k; ++m) f[m] = A118980_arr(m + 1, r);

    /* forward differences: f[j] becomes Delta^j f(0) */
    for (idx_t s = 1; s <= k; ++s)
        for (idx_t m = k; m >= s; --m)
            f[m] = f[m] - f[m - 1];

    seq_t res = f[k];
    mem_free(f);
    return res;
}
