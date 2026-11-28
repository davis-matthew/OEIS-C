/*
 * A172018  a(n) = A142458(2*n-1, n)/n.
 * https://oeis.org/A172018
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A142458(2*n-1, n)/n, where A142458 is the triangle T(m,k)
 *            = 1 if k=1 or k=m, else T(m,k) = (3*m-3*k+1)*T(m-1,k-1) +
 *            (3*k-2)*T(m-1,k). Each T is held as q*n + r (0 <= r < n), so
 *            a(n) = q is obtained without ever forming the larger value
 *            n*a(n)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 9, u128 n <= 14,
 *            big any n
 * Validated: full, pass, 190 terms through n = 190 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    seq_t *q = mem_new(seq_t, (size_t)n + 2);
    uint64_t *r = (uint64_t *)calloc((size_t)n + 2, sizeof(uint64_t));
    uint64_t nn = (uint64_t)n;

    /* T(1,1) = 1 */
    q[1] = (seq_t)(1 / nn);
    r[1] = 1 % nn;

    idx_t last = 2 * n - 1;
    for (idx_t i = 2; i <= last; ++i) {
        idx_t kmax = i < n ? i : n;
        for (idx_t k = kmax; k >= 2; --k) {
            if (k == i) {
                q[k] = (seq_t)(1 / nn);
                r[k] = 1 % nn;
            } else {
                uint64_t c1 = (uint64_t)(3 * i - 3 * k + 1);
                uint64_t c2 = (uint64_t)(3 * k - 2);
                uint64_t rs = c1 * r[k - 1] + c2 * r[k];
                seq_t nq = (seq_t)c1 * q[k - 1];
                nq += (seq_t)c2 * q[k];
                nq += (seq_t)(rs / nn);
                q[k] = nq;
                r[k] = rs % nn;
            }
        }
        /* k = 1 stays T(i,1) = 1, unchanged */
    }
    seq_t res = q[n];
    mem_free(q);
    free(r);
    return res;
}
