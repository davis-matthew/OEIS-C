/*
 * A341151  a(n) is the sum of the n-th row of the A341150 triangle.
 * https://oeis.org/A341151
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k) where T is the A341150 triangle:
 *            T(0,0)=1, and each nonzero T(i,j) adds its value to T(i+j,j)
 *            (j>0) and to T(3i+1-2j,2i+1-j); computed by direct DP over rows
 *            0..n
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static inline size_t A341151_tri(size_t i, size_t j)
{
    return i * (i + 1) / 2 + j;
}

seq_t a(idx_t n)
{
    size_t r = (size_t)n;
    size_t total = (r + 1) * (r + 2) / 2;
    seq_t *tri = mem_new(seq_t, total);
    if (tri == NULL) return (seq_t)0;
    tri[0] = (seq_t)1;
    for (size_t i = 0; i <= r; ++i) {
        for (size_t j = 0; j <= i; ++j) {
            seq_t val = tri[A341151_tri(i, j)];
            if (val == (seq_t)0) continue;
            if (j != 0) {
                size_t ni = i + j;
                if (ni <= r) tri[A341151_tri(ni, j)] += val;
            }
            size_t ni2 = 3 * i + 1 - 2 * j;
            size_t nj2 = 2 * i + 1 - j;
            if (ni2 <= r) tri[A341151_tri(ni2, nj2)] += val;
        }
    }
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k <= r; ++k) sum += tri[A341151_tri(r, k)];
    mem_free(tri);
    return sum;
}
