/*
 * A047082  a(n) = Sum_{i=0..floor(n/2)} A047080(n,i).
 * https://oeis.org/A047082
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor(n/2)} T(n,i), where T(h,k) = T(h-1,k-1) +
 *            T(h-1,k) - T(h-4,k-2) for h >= 4 (A047080 triangle); T(0,0)=1;
 *            T(1,0)=T(1,1)=1; T(2,k)=1 for k=0..2; T(3,0)=T(3,3)=1,
 *            T(3,1)=T(3,2)=2
 * Range:     u8 n <= 10, u16 n <= 19, u32 n <= 37, u64 n <= 73, u128 n <= 146,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t dim = N + 1;
    seq_t *T = mem_new(seq_t, dim * dim);
    if (T == NULL) return (seq_t)0;

    T[0] = 1;
    if (N >= 1) { T[1 * dim + 0] = 1; T[1 * dim + 1] = 1; }
    if (N >= 2) { T[2 * dim + 0] = 1; T[2 * dim + 1] = 1; T[2 * dim + 2] = 1; }
    if (N >= 3) {
        T[3 * dim + 0] = 1; T[3 * dim + 1] = 2;
        T[3 * dim + 2] = 2; T[3 * dim + 3] = 1;
    }
    for (size_t h = 4; h <= N; ++h) {
        for (size_t k = 0; k <= h; ++k) {
            seq_t v = 0;
            if (k > 0) v += T[(h - 1) * dim + (k - 1)];
            v += T[(h - 1) * dim + k];
            if (k >= 2) v -= T[(h - 4) * dim + (k - 2)];
            T[h * dim + k] = v;
        }
    }

    seq_t s = 0;
    for (size_t i = 0; i <= N / 2; ++i) s += T[N * dim + i];
    mem_free(T);
    return s;
}
