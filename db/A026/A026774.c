/*
 * A026774  a(n) = T(2n-1,n-2), T given by A026769.
 * https://oeis.org/A026774
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-2), where T is A026769: T(n,0)=T(n,n)=1,
 *            T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 14, u64 n <= 27, u128 n <= 53,
 *            big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t K = n - 2;
    idx_t R = 2 * n - 1;
    size_t w = (size_t)K + 1;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    for (idx_t r = 0; r <= R; ++r) {
        idx_t top = (r < K) ? r : K;
        for (idx_t c = 0; c <= top; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = (seq_t)1;
            } else if (r == 2 && c == 1) {
                v = (seq_t)2;
            } else {
                v = p1[c - 1] + p1[c];
                if (r >= 3 && c <= (r - 1) / 2)
                    v = v + p2[c - 1];
            }
            cur[c] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
