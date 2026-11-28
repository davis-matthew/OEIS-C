/*
 * A027244  a(n) = Sum_{k=0..n} (k+1) * A026769(n, n-k).
 * https://oeis.org/A027244
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,n-k), where T = A026769 triangle:
 *            T(n,0)=T(n,n)=1, T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 23, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    for (idx_t r = 0; r <= n; ++r) {
        for (idx_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = 1;
            } else if (r == 2 && c == 1) {
                v = 2;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                v = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                v = p1[c - 1] + p1[c];
            }
            cur[c] = v;
        }
        if (r < n) {
            seq_t *t = p2;
            p2 = p1;
            p1 = cur;
            cur = t;
        }
    }
    seq_t sum = 0;
    for (idx_t j = 0; j <= n; ++j) {
        sum += (seq_t)(n - j + 1) * cur[j];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
