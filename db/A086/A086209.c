/*
 * A086209  Number of partitions of n-th partition number into partition
 *          numbers.
 * https://oeis.org/A086209
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007279(A000041(n)), where A000041 is the partition
 *            numbers (Euler pentagonal recurrence) and A007279(N) is the
 *            number of partitions of N into parts from {A000041(k), k>=1},
 *            counted by a coin-change DP
 * Range:     u8 n <= 8, u16 n <= 12, u32 n <= 18, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

/* Fill p[0..m] with partition numbers; stops early (returns last index
   filled) once a value exceeds limit when limit_on is nonzero. */
static idx_t A086209_fill(seq_t *p, idx_t m, seq_t limit, int limit_on) {
    p[0] = 1;
    for (idx_t i = 1; i <= m; i++) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            if (k & 1) {
                pos += p[i - g1];
                if (g2 <= i) pos += p[i - g2];
            } else {
                neg += p[i - g1];
                if (g2 <= i) neg += p[i - g2];
            }
        }
        p[i] = pos - neg;
        if (limit_on && p[i] > limit) return i;
    }
    return m;
}

seq_t a(idx_t n) {
    /* N = p(n) */
    seq_t *pn = mem_new(seq_t, n + 1);
    A086209_fill(pn, n, 0, 0);
    seq_t Nv = pn[n];
    mem_free(pn);
    idx_t N = (idx_t)(unsigned long long)Nv;

    /* partition numbers <= N */
    seq_t *pp = mem_new(seq_t, N + 2);
    idx_t last = A086209_fill(pp, N + 1 > 1 ? N : 1, Nv, 1);
    idx_t *parts = (idx_t *)malloc(sizeof(idx_t) * (size_t)(N + 2));
    size_t np = 0;
    for (idx_t k = 1; k <= last; k++) {
        if (pp[k] <= Nv) parts[np++] = (idx_t)(unsigned long long)pp[k];
    }
    mem_free(pp);

    seq_t *dp = mem_new(seq_t, N + 1);
    dp[0] = 1;
    for (size_t i = 0; i < np; i++) {
        idx_t c = parts[i];
        for (idx_t j = c; j <= N; j++) dp[j] += dp[j - c];
    }
    seq_t result = dp[N];
    mem_free(dp);
    free(parts);
    return result;
}
