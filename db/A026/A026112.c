/*
 * A026112  a(n) = T(2n,n), where T is the array defined in A026105.
 * https://oeis.org/A026112
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n), where T(i,0)=1; T(1,1)=1; T(2,1)=T(2,2)=1; for
 *            i>=3, 1<=j<=i: T(i,j) = T(i-1,j-2) + T(i-1,j-1) + T(i-1,j), with
 *            T(i,j)=0 for j>i or j<0. Computed row by row, keeping columns
 *            0..n
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    if (N == 0) return (seq_t)1;
    long long w = N + 1;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *curr = mem_new(seq_t, w);
    prev[0] = (seq_t)1; /* row 0 */
    for (long long i = 1; i <= 2 * N; ++i) {
        for (long long j = 0; j < w; ++j) curr[j] = (seq_t)0;
        curr[0] = (seq_t)1;
        long long lim = (i < N) ? i : N; /* row i has entries j = 0..i */
        if (i <= 2) {
            for (long long j = 1; j <= lim; ++j) curr[j] = (seq_t)1;
        } else {
            for (long long j = 1; j <= lim; ++j) {
                seq_t s = prev[j - 1];
                if (j <= i - 1) s += prev[j];
                if (j >= 2) s += prev[j - 2];
                curr[j] = s;
            }
        }
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t res = prev[N];
    mem_free(prev);
    mem_free(curr);
    return res;
}
