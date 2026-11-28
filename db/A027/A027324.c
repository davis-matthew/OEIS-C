/*
 * A027324  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+2), with T given by A026120.
 * https://oeis.org/A027324
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+2), T = A026120 read as row n
 *            with 0-based positions 0..n+1; row 1 = 1,1,0; for i>=2:
 *            T(i,0)=1, T(i,1)=i-1, T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j)
 *            (2<=j<=i), T(i,i+1)=T(i-1,i-1)+T(i-1,i)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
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
    size_t cap = N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    prev[0] = 1; prev[1] = 1; prev[2] = 0;
    for (size_t i = 2; i <= N; ++i) {
        for (size_t j = 0; j < cap; ++j) cur[j] = 0;
        cur[0] = 1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j)
            cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = 0;
    for (size_t k = 0; k + 1 < N + 0 + 1 && k < N; ++k)
        s += prev[k] * prev[k + 2];
    mem_free(prev);
    mem_free(cur);
    return s;
}
