/*
 * A047083  a(n) = Sum_{i=0..floor((n+1)/2)} A047080(n,i).
 * https://oeis.org/A047083
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor((n+1)/2)} T(n,i), T = A047080 with T(h,k)
 *            = T(h-1,k-1) + T(h-1,k) - T(h-4,k-2) for h >= 4; T(0,0)=1;
 *            T(1,0)=T(1,1)=1; T(2,k)=1 (k=0..2); T(3,.)=1,2,2,1
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 37, u64 n <= 73, u128 n <= 146,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A047083_sums = NULL;
static idx_t A047083_rows = 0; /* number of rows with cached sums */

seq_t a(idx_t n)
{
    if (A047083_sums == NULL || n >= A047083_rows) {
        idx_t maxh = n;
        if (A047083_rows > 0 && maxh < 2 * A047083_rows) maxh = 2 * A047083_rows;
        if (maxh < 16) maxh = 16;
        size_t dim = (size_t)maxh + 1;
        seq_t *T = mem_new(seq_t, dim * dim);
        seq_t *S = mem_new(seq_t, dim);
        if (T == NULL || S == NULL) return (seq_t)0;

        T[0] = 1;
        T[1 * dim + 0] = 1; T[1 * dim + 1] = 1;
        T[2 * dim + 0] = 1; T[2 * dim + 1] = 1; T[2 * dim + 2] = 1;
        T[3 * dim + 0] = 1; T[3 * dim + 1] = 2; T[3 * dim + 2] = 2; T[3 * dim + 3] = 1;
        for (size_t h = 4; h <= (size_t)maxh; ++h) {
            for (size_t k = 0; k <= h; ++k) {
                seq_t v = T[(h - 1) * dim + k];
                if (k > 0) v += T[(h - 1) * dim + k - 1];
                if (k >= 2) v -= T[(h - 4) * dim + k - 2];
                T[h * dim + k] = v;
            }
        }
        for (size_t h = 0; h <= (size_t)maxh; ++h) {
            size_t lim = (h + 1) / 2;
            seq_t s = 0;
            for (size_t k = 0; k <= lim; ++k) s += T[h * dim + k];
            S[h] = s;
        }
        mem_free(T);
        if (A047083_sums) mem_free(A047083_sums);
        A047083_sums = S;
        A047083_rows = maxh + 1;
    }
    return A047083_sums[n];
}
