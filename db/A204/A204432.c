/*
 * A204432  Permanent of the n-th principal submatrix of A204431.
 * https://oeis.org/A204432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = (2*(i+j)+1) mod 3
 *            (A204431); computed by a DP over column-class usage, since
 *            entries depend only on (i+j) mod 3
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static const int w[3] = {1, 0, 2};
    long long N = (long long)n;
    long long C[3];
    for (int b = 0; b < 3; b++) C[b] = 0;
    for (long long j = 1; j <= N; j++) C[j % 3]++;

    long long d1 = C[1] + 1, d2 = C[2] + 1;
    long long size = (C[0] + 1) * d1 * d2;
    seq_t *dp = mem_new(seq_t, size);
    dp[0] = 1;
    for (long long u0 = 0; u0 <= C[0]; u0++) {
        for (long long u1 = 0; u1 <= C[1]; u1++) {
            for (long long u2 = 0; u2 <= C[2]; u2++) {
                long long idx = (u0 * d1 + u1) * d2 + u2;
                long long i = u0 + u1 + u2 + 1; /* row being placed */
                if (i > N) continue;
                int ra = (int)(i % 3);
                long long u[3] = {u0, u1, u2};
                for (int b = 0; b < 3; b++) {
                    int wt = w[(ra + b) % 3];
                    if (wt == 0) continue;
                    long long avail = C[b] - u[b];
                    if (avail <= 0) continue;
                    long long v0 = u0 + (b == 0), v1 = u1 + (b == 1), v2 = u2 + (b == 2);
                    long long nidx = (v0 * d1 + v1) * d2 + v2;
                    dp[nidx] += dp[idx] * (seq_t)(wt * avail);
                }
            }
        }
    }
    seq_t res = dp[(C[0] * d1 + C[1]) * d2 + C[2]];
    mem_free(dp);
    return res;
}
