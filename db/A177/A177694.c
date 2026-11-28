/*
 * A177694  Triangle t(n,m) = p(n)/ (p(m)*p(n-m) ) read by rows, where p(n>=1)
 *          = 1, -1, 2, 10, 10, -160, -2080,.. are partial products of
 *          A106852.
 * https://oeis.org/A177694
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   t(n,m) = p(n)/(p(m)*p(n-m)), p(0)=1, p(k+1) = Product_{i=0..k}
 *            (-1)^i*A106852(i), A106852(i) = A106852(i-1) - 3*A106852(i-2),
 *            A106852(0)=A106852(1)=1; a(k) is the k-th entry of the triangle
 *            read by rows. Computed as Product_{j=1..m} q(n-m+j)/q(j) with
 *            q(k) = p(k)/p(k-1) = (-1)^(k-1)*A106852(k-1)
 * Range:     i8 n <= 29, i16 n <= 47, i32 n <= 59, i64 n <= 59, i128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t m = n - r * (r + 1) / 2;
    if (m > r - m)
        m = r - m;
    if (m == 0)
        return (seq_t)1;

    size_t sz = (size_t)r + 2;
    seq_t *q = mem_new(seq_t, sz);
    seq_t am2 = (seq_t)1, am1 = (seq_t)1;
    for (idx_t k = 1; k <= r; ++k) {
        seq_t ak;
        if (k == 1)
            ak = (seq_t)1;
        else if (k == 2)
            ak = (seq_t)1;
        else {
            ak = am1 - 3 * am2;
            am2 = am1;
            am1 = ak;
        }
        /* ak = A106852(k-1) */
        q[k] = ((k - 1) & 1) ? (seq_t)(0 - ak) : ak;
    }

    seq_t t = (seq_t)1;
    for (idx_t j = 1; j <= m; ++j) {
        t = t * q[r - m + j];
        t = t / q[j];
    }
    mem_free(q);
    return t;
}
