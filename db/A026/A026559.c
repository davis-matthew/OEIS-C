/*
 * A026559  a(n) = T(2*n, n-1), where T is given by A026552.
 * https://oeis.org/A026559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026552(2*n, n-1) = T(2n, n-1), where T(0,0)=1; T(1,k)=1
 *            (k=0..2); T(r,0)=T(r,2r)=1; T(r,1)=T(r,2r-1)=r/2+1 for even
 *            r>=2; otherwise T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for even
 *            r, and T(r,k)=T(r-1,k-2)+T(r-1,k) for odd r. Only columns 0..n-1
 *            are computed
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 32, u128 n <= 62,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t W = (size_t)n;                 /* columns 0..n-1 */
    seq_t *prev = mem_new(seq_t, W);
    seq_t *cur  = mem_new(seq_t, W);
    idx_t rmax = 2 * n;
    for (idx_t r = 0; r <= rmax; ++r) {
        for (size_t k = 0; k < W; ++k) {
            idx_t kk = (idx_t)k;
            seq_t v;
            if (kk > 2 * r) {
                v = 0;
            } else if (r == 0) {
                v = 1;
            } else if (r == 1) {
                v = 1;
            } else if (kk == 0 || kk == 2 * r) {
                v = 1;
            } else if ((r & 1) == 0 && (kk == 1 || kk == 2 * r - 1)) {
                v = (seq_t)(r / 2) + 1;
            } else {
                v = 0;
                if (kk >= 2) v += prev[k - 2];
                v += prev[k];
                if ((r & 1) == 0) v += prev[k - 1];
            }
            cur[k] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[W - 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
