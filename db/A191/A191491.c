/*
 * A191491  Diagonal sums of triangle A191490.
 * https://oeis.org/A191491
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), where T is the triangle
 *            A191490: T(0,0)=1, T(r,0)=1, T(r,k)=T(r-1,k)+(r-1)*T(r-1,k-1)
 *            for 1<=k<=r-1, T(r,r)=(r-1)*T(r-1,r-1)+1
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 21, u64 n <= 35, u128 n <= 60,
 *            big any n
 * Validated: full, pass, 105 terms through n = 104 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    seq_t *sums = mem_new(seq_t, (size_t)(N + 1));
    seq_t *prev = mem_new(seq_t, (size_t)(N + 2));
    seq_t *cur  = mem_new(seq_t, (size_t)(N + 2));
    seq_t result;

    prev[0] = (seq_t)1;
    sums[0] += (seq_t)1;

    for (long long r = 1; r <= N; ++r) {
        long long lim = N - r;
        if (lim > r) lim = r;
        cur[0] = (seq_t)1;
        for (long long k = 1; k <= lim; ++k) {
            if (k < r)
                cur[k] = prev[k] + (seq_t)(r - 1) * prev[k - 1];
            else
                cur[k] = (seq_t)(r - 1) * prev[r - 1] + (seq_t)1;
        }
        for (long long k = 0; k <= lim; ++k)
            sums[r + k] += cur[k];
        seq_t *t = prev; prev = cur; cur = t;
    }

    result = sums[N];
    mem_free(sums);
    mem_free(prev);
    mem_free(cur);
    return result;
}
