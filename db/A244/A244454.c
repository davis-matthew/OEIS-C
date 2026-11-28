/*
 * A244454  Number T(n,k) of unlabeled rooted trees with n nodes such that the
 *          minimal outdegree of inner nodes equals k; triangle T(n,k), n>=1,
 *          0<=k<=n-1, read by rows.
 * https://oeis.org/A244454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = G_k(n) - G_{k+1}(n) for n>=2 and T(1,0)=1, T(n,0)=0 for
 *            n>=2, where G_k(n) counts rooted trees with n nodes whose inner
 *            nodes all have outdegree >= k (G_k(1)=1; G_k(n) = number of
 *            multisets of >=k such trees with total size n-1). Triangle read
 *            by rows, offset 1
 * Range:     u8 n <= 37, u16 n <= 106, u32 n <= 326, u64 n <= 1129,
 *            u128 n <= 3917, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

/* g[1..N] = trees with all inner outdegrees >= kk (kk>=1) */
static void a244454_gk(idx_t N, idx_t kk, seq_t *g) {
    idx_t W = N + 1;
    seq_t *dp = mem_new(seq_t, kk * W);
    seq_t *E = mem_new(seq_t, W);
    seq_t *B = mem_new(seq_t, W + 1);
    dp[0] = 1;
    E[0] = 1;
    for (idx_t n = 1; n <= N; n++) {
        if (n == 1) g[1] = 1;
        else {
            seq_t s = E[n - 1];
            for (idx_t j = 0; j < kk; j++) s -= dp[j * W + (n - 1)];
            g[n] = s;
        }
        if (n > N - 1) break;
        seq_t c = g[n];
        if (c == 0) continue;
        idx_t tmax = (N - 1) / n;
        B[0] = 1;
        for (idx_t t = 1; t <= tmax; t++)
            B[t] = B[t - 1] * (c + (seq_t)(t - 1)) / (seq_t)t;
        for (idx_t m = N - 1; m >= n; m--) {
            seq_t s = 0;
            for (idx_t t = 1; t * n <= m; t++) s += B[t] * E[m - t * n];
            E[m] += s;
        }
        for (idx_t j = kk; j-- > 1;) {
            for (idx_t m = N - 1; m >= n; m--) {
                seq_t s = 0;
                for (idx_t t = 1; t <= j && t * n <= m; t++)
                    s += B[t] * dp[(j - t) * W + (m - t * n)];
                dp[j * W + m] += s;
            }
        }
    }
    mem_free(dp);
    mem_free(E);
    mem_free(B);
}

seq_t a(idx_t m) {
    idx_t n = 1;
    while (n * (n + 1) / 2 < m) n++;
    idx_t k = m - n * (n - 1) / 2 - 1;
    if (n == 1) return 1;
    if (k == 0) return 0;
    seq_t *g1 = mem_new(seq_t, n + 1);
    seq_t *g2 = mem_new(seq_t, n + 1);
    a244454_gk(n, k, g1);
    a244454_gk(n, k + 1, g2);
    seq_t r = g1[n] - g2[n];
    mem_free(g1);
    mem_free(g2);
    return r;
}
