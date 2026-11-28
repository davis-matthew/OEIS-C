/*
 * A026779  a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), T given by A026769.
 * https://oeis.org/A026779
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), T = A026769
 *            (T(n,0)=T(n,n)=1; T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=floor((n-1)/2), else
 *            T(n-1,k-1)+T(n-1,k))
 * Range:     u8 n <= 10, u16 n <= 19, u32 n <= 38, u64 n <= 74, u128 n <= 147,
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
    seq_t *p2 = mem_new(seq_t, (size_t)m + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)m + 2);
    seq_t *cur = mem_new(seq_t, (size_t)m + 2);
    seq_t sum = 0;

    for (idx_t r = 0; r <= n; ++r) {
        idx_t lim = (r < m) ? r : m;
        for (idx_t c = 0; c <= lim; ++c) {
            seq_t val;
            if (c == 0 || c == r) {
                val = 1;
            } else if (r == 2 && c == 1) {
                val = 2;
            } else {
                val = p1[c - 1] + p1[c];
                if (r >= 3 && c <= (r - 1) / 2)
                    val = val + p2[c - 1];
            }
            cur[c] = val;
        }
        if (r >= n - r)
            sum = sum + cur[n - r];
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
