/*
 * A294011  Number of multisets of exactly nine nonempty words with a total of
 *          n letters over n-ary alphabet such that within each prefix of a
 *          word every letter of the alphabet is at least as frequent as the
 *          subsequent alphabet letter.
 * https://oeis.org/A294011
 *
 * Offset:    9    (a(9) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n y^9] Product_{j>=1} 1/(1-y*x^j)^A000085(j)
 * Range:     u8 n <= 14, u16 n <= 18, u32 n <= 26, u64 n <= 39, u128 n <= 62,
 *            big any n
 * Validated: full, pass, 800 terms through n = 808 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A294011_inv(idx_t n)
{
    seq_t prev = 1, cur = 1;
    idx_t i;
    if (n < 2)
        return cur;
    for (i = 2; i <= n; i++) {
        seq_t next = cur + (seq_t)(i - 1) * prev;
        prev = cur;
        cur = next;
    }
    return cur;
}

seq_t a(idx_t n)
{
    int N = (int)n;
    int j, k, m, c;
    seq_t *b = mem_new(seq_t, N + 2);
    seq_t *dp = mem_new(seq_t, 10 * (N + 1));
    seq_t res;
    b[0] = 1;
    if (N >= 1) b[1] = 1;
    for (j = 2; j <= N; j++)
        b[j] = b[j - 1] + (seq_t)(j - 1) * b[j - 2];
    (void)A294011_inv;
    dp[0] = 1; /* k=0, m=0 */
    for (j = 1; j <= N; j++) {
        seq_t mc[10];
        mc[0] = 1;
        for (c = 1; c <= 9; c++)
            mc[c] = mc[c - 1] * (b[j] + (seq_t)(c - 1)) / (seq_t)c;
        for (k = 9; k >= 1; k--) {
            for (m = N; m >= j; m--) {
                seq_t s = 0;
                for (c = 1; c <= k && c * j <= m; c++)
                    s += dp[(k - c) * (N + 1) + (m - c * j)] * mc[c];
                dp[k * (N + 1) + m] += s;
            }
        }
    }
    res = dp[9 * (N + 1) + N];
    mem_free(b);
    mem_free(dp);
    return res;
}
