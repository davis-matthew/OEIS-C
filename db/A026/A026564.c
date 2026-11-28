/*
 * A026564  a(n) = Sum_{j=0..n} T(n, j), where T is given by A026552.
 * https://oeis.org/A026564
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n} A026552(n,j); T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=floor(n/2)+1 for even n>=2, T(0,0)=1, T(1,k)=1,
 *            even n: T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k), odd n>=3:
 *            T(n,k)=T(n-1,k-2)+T(n-1,k)
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 25, u64 n <= 49, u128 n <= 99,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t W = (size_t)n + 1;
    seq_t *prev = mem_new(seq_t, W + 2);
    seq_t *cur  = mem_new(seq_t, W + 2);
    prev[0] = (seq_t)1;
    for (idx_t r = 1; r <= n; ++r) {
        size_t last = (size_t)(2 * r);
        for (size_t i = 0; i < W; ++i) {
            seq_t v;
            if (i > last) v = (seq_t)0;
            else if (i == 0 || i == last) v = (seq_t)1;
            else if (r == 1) v = (seq_t)1;
            else if ((r & 1) == 0 && (i == 1 || i == last - 1))
                v = (seq_t)(r / 2 + 1);
            else {
                v = prev[i];
                if (i >= 2) v += prev[i - 2];
                if ((r & 1) == 0 && i >= 1) v += prev[i - 1];
            }
            cur[i] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    for (size_t i = 0; i < W; ++i) s += prev[i];
    mem_free(prev);
    mem_free(cur);
    return s;
}
