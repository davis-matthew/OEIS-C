/*
 * A026775  a(n) = T(n, floor(n/2)), T given by A026769.
 * https://oeis.org/A026775
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T is the triangle of A026769:
 *            T(n,0)=T(n,n)=1; T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 29, u64 n <= 55, u128 n <= 106,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n / 2;
    size_t w = (size_t)m + 1;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    for (idx_t r = 0; r <= n; ++r) {
        idx_t top = r < m ? r : m;
        for (idx_t c = 0; c <= top; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = (seq_t)1;
            } else if (r == 2 && c == 1) {
                v = (seq_t)2;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                v = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                v = p1[c - 1] + p1[c];
            }
            cur[c] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[m];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
