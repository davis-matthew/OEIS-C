/*
 * A129580  Row sums of triangle A129577.
 * https://oeis.org/A129580
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T(0,0)=1, T(1,0)=T(1,1)=1,
 *            T(n,0) = T(n-1,0) + T(n-1,n-1), T(n,k) = T(n-1,k) + T(n,k-1) for
 *            1<=k<n, T(n,n) = T(n,n-1) (n>=2) [triangle A129577]
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *curr = mem_new(seq_t, N + 2);
    prev[0] = (seq_t)1;
    prev[1] = (seq_t)1;
    for (size_t r = 2; r <= N; ++r) {
        curr[0] = prev[0] + prev[r - 1];
        for (size_t k = 1; k < r; ++k) {
            curr[k] = prev[k] + curr[k - 1];
        }
        curr[r] = curr[r - 1];
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k <= N; ++k) sum += prev[k];
    mem_free(prev);
    mem_free(curr);
    return sum;
}
