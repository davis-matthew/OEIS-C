/*
 * A027238  Greatest number in row n of array T given by A026769.
 * https://oeis.org/A027238
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{0<=k<=n} T(n,k), where T is A026769:
 *            T(n,0)=T(n,n)=1; T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 28, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cu = mem_new(seq_t, len);
    seq_t best = 1;
    for (idx_t r = 0; r <= n; ++r) {
        seq_t mx = 1;
        for (idx_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) v = 1;
            else if (r == 2 && c == 1) v = 2;
            else if (r >= 3 && c <= (r - 1) / 2) v = p1[c - 1] + p1[c] + p2[c - 1];
            else v = p1[c - 1] + p1[c];
            cu[c] = v;
            if (v > mx) mx = v;
        }
        best = mx;
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return best;
}
