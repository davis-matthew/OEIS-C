/*
 * A026089  a(n) = T(2n,n), where T is the array defined in A026082.
 * https://oeis.org/A026089
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n) with T from A026082: rows 0..3 are binomial, row
 *            4 = 1,1,4,3,6,3,4,1,1; for r>=5, T(r,0)=T(r,2r)=1,
 *            T(r,1)=T(r,2r-1)=r-3, T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for
 *            2<=k<=2r-2. a(0)=1, a(1)=2
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)2;
    idx_t R = 2 * n;
    size_t sz = (size_t)(2 * R + 3);
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    for (int i = 0; i < 9; ++i) prev[i] = (seq_t)row4[i];
    for (idx_t r = 5; r <= R; ++r) {
        idx_t len = 2 * r + 1;
        for (idx_t k = 0; k < len; ++k) {
            if (k == 0 || k == len - 1) cur[k] = (seq_t)1;
            else if (k == 1 || k == len - 2) cur[k] = (seq_t)(r - 3);
            else cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
