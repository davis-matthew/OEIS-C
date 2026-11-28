/*
 * A026091  a(n) = T(4n,n), where T is the array defined in A026082.
 * https://oeis.org/A026091
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(4n,n), T from A026082: T(r,0)=T(r,2r)=1,
 *            T(r,1)=T(r,2r-1)=r-3, T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for
 *            r>=5, row 4 = 1,1,4,3,6,3,4,1,1; a(0)=a(1)=1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t w = (size_t)n + 1;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    for (size_t k = 0; k < w && k < 9; ++k) prev[k] = (seq_t)row4[k];
    idx_t rows = 4 * n;
    for (idx_t r = 5; r <= rows; ++r) {
        idx_t top = 2 * r;
        for (idx_t k = 0; k <= n; ++k) {
            seq_t v;
            if (k > top) v = (seq_t)0;
            else if (k == 0 || k == top) v = (seq_t)1;
            else if (k == 1 || k == top - 1) v = (seq_t)(r - 3);
            else {
                v = prev[k];
                v += prev[k - 1];
                v += prev[k - 2];
            }
            cur[k] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
