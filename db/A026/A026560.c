/*
 * A026560  a(n) = T(2*n, n-2), where T is given by A026552.
 * https://oeis.org/A026560
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026552(2*n, n-2), computed row by row from T(0,0)=1,
 *            T(1,0..2)=1, T(r,0)=T(r,2r)=1, T(r,1)=T(r,2r-1)=floor(r/2)+1 for
 *            even r>=2, else T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for even r
 *            and T(r-1,k-2)+T(r-1,k) for odd r (only columns <= n-2 are kept)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 32, u128 n <= 62,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t W = (size_t)(n - 1);             /* columns 0..n-2 */
    seq_t *prev = mem_new(seq_t, W);
    seq_t *cur  = mem_new(seq_t, W);
    size_t R = (size_t)(2 * n);
    size_t r, i;

    prev[0] = (seq_t)1;                     /* row 0 */
    if (W > 1) prev[1] = (seq_t)0;
    /* row 1: 1,1,1 */
    {
        for (i = 0; i < W; ++i) {
            cur[i] = (i <= 2) ? (seq_t)1 : (seq_t)0;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    for (r = 2; r <= R; ++r) {
        size_t last = 2 * r;
        for (i = 0; i < W; ++i) {
            seq_t v;
            if (i > last) {
                v = (seq_t)0;
            } else if (i == 0 || i == last) {
                v = (seq_t)1;
            } else if ((r & 1) == 0 && (i == 1 || i == last - 1)) {
                v = (seq_t)(r / 2 + 1);
            } else {
                v = prev[i];
                if (i >= 2) v += prev[i - 2];
                if ((r & 1) == 0) v += prev[i - 1];
            }
            cur[i] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[W - 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
