/*
 * A027323  a(n) = Sum_{k=0..m} T(n,k) * T(n,k+1), where m=0 for n=1; m=n for
 *          n >= 2; and T is given by A026120.
 * https://oeis.org/A027323
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..m} T(n,k)*T(n,k+1), m=0 if n=1, m=n if n>=2;
 *            rows of T (A026120, array-indexed) by T(i,0)=1, T(i,1)=i-1,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) (2<=j<=i),
 *            T(i,i+1)=T(i-1,i-1)+T(i-1,i); row 1 = 1,1,0
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, N + 3);
    seq_t *cur = mem_new(seq_t, N + 3);
    prev[0] = (seq_t)1; prev[1] = (seq_t)1; prev[2] = (seq_t)0;
    for (size_t i = 2; i <= N; ++i) {
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j)
            cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    if (N == 1) {
        s = prev[0] * prev[1];
    } else {
        for (size_t k = 0; k <= N; ++k)
            s += prev[k] * prev[k + 1];
    }
    mem_free(prev);
    mem_free(cur);
    return s;
}
