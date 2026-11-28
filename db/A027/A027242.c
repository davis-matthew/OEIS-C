/*
 * A027242  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026769.
 * https://oeis.org/A027242
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), T = A026769 triangle:
 *            T(n,0)=T(n,n)=1, T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    p1[0] = (seq_t)1; /* row 0 */
    for (size_t r = 1; r <= N; ++r) {
        for (size_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) v = (seq_t)1;
            else if (r == 2 && c == 1) v = (seq_t)2;
            else if (r >= 3 && c <= (r - 1) / 2) v = p1[c - 1] + p2[c - 1] + p1[c];
            else v = p1[c - 1] + p1[c];
            cur[c] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* p1 holds row n */
    seq_t s = (seq_t)0;
    for (size_t k = 0; k + 3 <= N; ++k)
        s += p1[k] * p1[k + 3];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
