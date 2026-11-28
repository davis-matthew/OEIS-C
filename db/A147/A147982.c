/*
 * A147982  Expansion of Product_{k > 0} (1 + f(k)*x^k), where f(k) =
 *          A147952(A004001(k)).
 * https://oeis.org/A147982
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>0} (1 + f(k)*x^k), f(k) =
 *            A147952(A004001(k)); computed by a knapsack-style DP over k
 * Range:     u8 n <= 18, u16 n <= 44, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    /* A004001 table H[1..n] (indices/values are small) */
    idx_t *H = (idx_t *)calloc((size_t)n + 3, sizeof(idx_t));
    if (!H) return (seq_t)0;
    H[1] = 1; H[2] = 1;
    for (idx_t i = 3; i <= n; i++) {
        idx_t p = H[i - 1];
        H[i] = H[p] + H[i - p];
    }
    idx_t m = 2;
    for (idx_t i = 1; i <= n; i++) if (H[i] > m) m = H[i];

    /* A147952 table up to m */
    seq_t *A = mem_new(seq_t, (size_t)m + 1);
    A[0] = (seq_t)0; A[1] = (seq_t)1; A[2] = (seq_t)1;
    for (idx_t i = 3; i <= m; i++) {
        seq_t r;
        if (i % 3 == 0) {
            r = A[(idx_t)A[i / 3]];
        } else if (i % 3 == 1) {
            r = A[(idx_t)A[(i - 1) / 3]];
        } else {
            r = A[i - (idx_t)A[(i - 2) / 3]];
        }
        A[i] = A[(idx_t)A[i - 2]] + r;
    }

    seq_t *dp = mem_new(seq_t, (size_t)n + 1);
    dp[0] = (seq_t)1;
    for (idx_t k = 1; k <= n; k++) {
        seq_t fk = A[H[k]];
        for (idx_t j = n; j >= k; j--) {
            dp[j] += fk * dp[j - k];
        }
    }
    seq_t res = dp[n];
    mem_free(dp);
    mem_free(A);
    free(H);
    return res;
}
