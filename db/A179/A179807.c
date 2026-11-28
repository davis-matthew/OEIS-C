/*
 * A179807  Antidiagonal sums of A175105.
 * https://oeis.org/A179807
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A175105(n+1-k, k), the antidiagonal sums of
 *            the triangle A175105(n,k) with T(n,1)=1,
 *            T(n,k)=Sum_{i=1..k-1}(T(n-i,k-1)+T(n-i,k)); computed by DP with
 *            column prefix sums
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 30, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    size_t W = N + 1;
    /* P[k*W + m] = sum_{m'<=m} T(m',k) */
    seq_t *P = mem_new(seq_t, W * W);
    for (size_t r = 1; r <= N; ++r) {
        for (size_t k = 1; k <= r; ++k) {
            seq_t t;
            if (k == 1) {
                t = (seq_t)1;
            } else {
                size_t lo = r - k;
                t = (P[(k - 1) * W + (r - 1)] - P[(k - 1) * W + lo])
                  + (P[k * W + (r - 1)] - P[k * W + lo]);
            }
            P[k * W + r] = P[k * W + (r - 1)] + t;
        }
    }
    seq_t sum = 0;
    for (size_t k = 1; k <= N; ++k) {
        size_t r = N + 1 - k;
        if (r < k) break;
        sum += P[k * W + r] - P[k * W + (r - 1)];
    }
    mem_free(P);
    return sum;
}
