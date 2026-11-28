/*
 * A027245  Sum of squares of numbers in row n of array T given by A026769.
 * https://oeis.org/A027245
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)^2, where T is A026769:
 *            T(n,0)=T(n,n)=1; T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 14, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    seq_t sum = 0;
    for (idx_t r = 0; r <= n; ++r) {
        sum = 0;
        for (idx_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = 1;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                v = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                v = p1[c - 1] + p1[c];
            }
            cur[c] = v;
            sum += v * v;
        }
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
