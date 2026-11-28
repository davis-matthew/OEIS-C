/*
 * A204256  Permanent of the n-th principal submatrix of A204255.
 * https://oeis.org/A204256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = 1 + ((i+j) mod 4),
 *            i,j = 1..n (A204255 as a symmetric matrix); computed by DP over
 *            remaining column-class counts
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 36 terms through n = 35 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    size_t C[4] = {0, 0, 0, 0};
    for (size_t j = 1; j <= N; j++) C[j % 4]++;
    size_t B = N / 4 + 2;
    size_t stride[4];
    stride[0] = 1;
    for (int k = 1; k < 4; k++) stride[k] = stride[k - 1] * B;
    size_t total = stride[3] * B;
    seq_t *dp = mem_new(seq_t, total);
    size_t start = 0;
    for (int k = 0; k < 4; k++) start += C[k] * stride[k];
    dp[start] = (seq_t)1;
    for (size_t i = 1; i <= N; i++) {
        for (size_t s = 0; s <= start; s++) {
            if (dp[s] == 0) continue;
            seq_t v = dp[s];
            dp[s] = 0;
            size_t rem = s;
            for (int k = 0; k < 4; k++) {
                size_t d = rem % B;
                rem /= B;
                if (d == 0) continue;
                seq_t w = (seq_t)(d * (1 + ((i + (size_t)k) % 4)));
                dp[s - stride[k]] += v * w;
            }
        }
    }
    seq_t res = dp[0];
    mem_free(dp);
    return res;
}
