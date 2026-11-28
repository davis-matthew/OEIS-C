/*
 * A026890  T(2n+1,n+4), T given by A026769.
 * https://oeis.org/A026890
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n+1, n+4), where T is A026769: T(n,0)=T(n,n)=1;
 *            T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n + 1;
    idx_t target = n + 4;
    size_t sz = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t result;

    for (idx_t r = 0; r <= R; ++r) {
        for (idx_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = (seq_t)1;
            } else if (r == 2) {
                v = (seq_t)2;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                v = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                v = p1[c - 1] + p1[c];
            }
            cur[c] = v;
        }
        if (r == R) break;
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    result = cur[target];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
