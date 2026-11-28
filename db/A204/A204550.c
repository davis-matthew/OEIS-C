/*
 * A204550  Permanent of the n-th principal submatrix of A204549.
 * https://oeis.org/A204550
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = A204549-style
 *            f(i+j), f(s) = 1 if s mod 4 is 0 or 3, else 0 (i,j = 1..n);
 *            computed by a DP over how many columns of each residue class mod
 *            4 are already used
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    int N = (int)n;
    int sz[4] = {0, 0, 0, 0};
    for (int j = 1; j <= N; j++) sz[j & 3]++;
    int stride[4];
    int total = 1;
    for (int c = 0; c < 4; c++) {
        stride[c] = total;
        total *= (sz[c] + 1);
    }
    seq_t *dp = mem_new(seq_t, total);
    dp[0] = 1;
    for (int idx = 0; idx < total; idx++) {
        seq_t v = dp[idx];
        if (v == 0) continue;
        int u[4];
        int sum = 0;
        for (int c = 0; c < 4; c++) {
            u[c] = (idx / stride[c]) % (sz[c] + 1);
            sum += u[c];
        }
        if (sum >= N) continue;
        int i = sum + 1;
        for (int c = 0; c < 4; c++) {
            int r = (i + c) & 3;
            if (r != 0 && r != 3) continue;
            int avail = sz[c] - u[c];
            if (avail <= 0) continue;
            dp[idx + stride[c]] += v * (seq_t)avail;
        }
    }
    seq_t res = dp[total - 1];
    mem_free(dp);
    return res;
}
