/*
 * A194796  Imbalance of the number of parts of all partitions of n.
 * https://oeis.org/A194796
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} (-1)^(k-1)*A138135(k), where A138135(n) =
 *            (tau(n)-tau(n-1)) + Sum_{k>=1} (-1)^(k-1) *
 *            [A138135(n-k(3k-1)/2) + A138135(n-k(3k+1)/2)], A138135(0)=0,
 *            A138135(1)=0
 * Range:     i8 n <= 15, i16 n <= 41, i32 n <= 122, i64 n <= 402,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *S_cache = NULL;   /* prefix alternating sums */
static size_t S_max = 0;

static void A194796_ensure(size_t N)
{
    if (N <= S_max && S_cache != NULL) return;
    size_t M = N < 64 ? 64 : N;
    if (M < 2 * S_max) M = 2 * S_max;

    unsigned int *tau = (unsigned int *)malloc((M + 1) * sizeof(unsigned int));
    for (size_t i = 0; i <= M; ++i) tau[i] = 0;
    for (size_t i = 1; i <= M; ++i)
        for (size_t j = i; j <= M; j += i) ++tau[j];

    seq_t *A = mem_new(seq_t, M + 1);
    seq_t *S = mem_new(seq_t, M + 1);

    A[0] = 0;
    S[0] = 0;
    for (size_t n = 1; n <= M; ++n) {
        long long t = (n >= 2) ? (long long)tau[n] - (long long)tau[n - 1] : 0;
        seq_t v = (seq_t)t;
        for (size_t k = 1; ; ++k) {
            size_t g1 = k * (3 * k - 1) / 2;
            size_t g2 = k * (3 * k + 1) / 2;
            if (g1 >= n) break;
            if (k & 1) {
                v += A[n - g1];
                if (g2 < n) v += A[n - g2];
            } else {
                v -= A[n - g1];
                if (g2 < n) v -= A[n - g2];
            }
        }
        A[n] = v;
        if (n & 1) S[n] = S[n - 1] + v;
        else       S[n] = S[n - 1] - v;
    }

    free(tau);
    mem_free(A);
    if (S_cache != NULL) mem_free(S_cache);
    S_cache = S;
    S_max = M;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    A194796_ensure((size_t)n);
    return S_cache[(size_t)n];
}
