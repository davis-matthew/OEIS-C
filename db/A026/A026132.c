/*
 * A026132  a(n) = A026120(2n,n+1).
 * https://oeis.org/A026132
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026120(2n,n+1); in the flat A026120 triangle, T(i,0)=1,
 *            T(i,1)=i-1 (i>=2), T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for
 *            j>=2, with T(1,*)=[1,1,0]; DP over rows 2..2n keeping columns
 *            0..n+1
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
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
    size_t cols = N + 2;
    seq_t *p = mem_new(seq_t, cols);
    if (!p) abort();
    p[0] = (seq_t)1;
    p[1] = (seq_t)1;
    for (size_t i = 2; i <= 2 * N; ++i) {
        size_t top = i + 1;
        if (top > N + 1) top = N + 1;
        for (size_t j = top; j >= 2; --j) {
            p[j] = p[j - 2] + p[j - 1] + p[j];
        }
        p[1] = (seq_t)(i - 1);
        p[0] = (seq_t)1;
    }
    seq_t r = p[N + 1];
    mem_free(p);
    return r;
}
