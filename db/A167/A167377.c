/*
 * A167377  Complement of the range of A000009.
 * https://oeis.org/A167377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th nonnegative integer m that is not equal to
 *            A000009(k) for any k >= 0; computed by a DP for partitions into
 *            distinct parts (capped), then a sieve-style marking
 * Range:     u8 n <= 230, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t L = n + 100;
    for (;;) {
        size_t K = 64;
        idx_t *dp = NULL;
        for (;;) {
            size_t i, j;
            dp = (idx_t *)malloc((K + 1) * sizeof(idx_t));
            for (j = 0; j <= K; j++) dp[j] = 0;
            dp[0] = 1;
            for (i = 1; i <= K; i++) {
                for (j = K; j >= i; j--) {
                    idx_t v = dp[j] + dp[j - i];
                    if (v > L + 1) v = L + 1;
                    dp[j] = v;
                }
            }
            if (dp[K] <= L) {
                free(dp);
                K *= 2;
                continue;
            }
            break;
        }
        {
            unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
            size_t k;
            idx_t m, cnt = 0;
            for (k = 0; k <= K; k++)
                if (dp[k] <= L) mark[dp[k]] = 1;
            free(dp);
            for (m = 0; m <= L; m++) {
                if (!mark[m]) {
                    cnt++;
                    if (cnt == n) {
                        free(mark);
                        return (seq_t)m;
                    }
                }
            }
            free(mark);
        }
        L *= 2;
    }
}
