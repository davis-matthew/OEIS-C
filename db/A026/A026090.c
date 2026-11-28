/*
 * A026090  a(n) = T(3n,n), where T is the array defined in A026082.
 * https://oeis.org/A026090
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(3n,n), T from A026082: T(r,0)=T(r,2r)=1,
 *            T(r,1)=T(r,2r-1)=r-3, T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for
 *            r>=5; row 4 = 1,1,4,3,6,3,4,1,1; a(0)=1, a(1)=3
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)3;

    static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    idx_t R = 3 * n;
    seq_t *v = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t k = 0; k <= n && k <= 8; ++k)
        v[k] = (seq_t)row4[k];

    for (idx_t r = 5; r <= R; ++r) {
        idx_t top = (n < 2 * r) ? n : 2 * r;
        for (idx_t kk = top + 1; kk-- > 0; ) {
            idx_t k = kk;
            if (k == 0 || k == 2 * r) {
                v[k] = (seq_t)1;
            } else if (k == 1 || k == 2 * r - 1) {
                v[k] = (seq_t)(r - 3);
            } else {
                seq_t s = v[k - 2] + v[k - 1] + v[k];
                v[k] = s;
            }
        }
    }
    seq_t res = v[n];
    mem_free(v);
    return res;
}
