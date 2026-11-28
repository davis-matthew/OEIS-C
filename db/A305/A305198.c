/*
 * A305198  Number of set partitions of [2n+1] with symmetric block size list
 *          of length A109613(n).
 * https://oeis.org/A305198
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A275281(2n+1, A109613(n)) = sum over palindromic
 *            compositions (s_1..s_j, c, s_j..s_1) of 2n+1, j = floor(n/2), of
 *            prod_i C(rem_i - 1, s_i - 1) (blocks ordered by least element);
 *            computed by DP on prefix sums
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long nn = (long long)n;
    long long N = 2 * nn + 1;
    long long j = nn / 2;
    long long W = N + 1;
    seq_t *C = mem_new(seq_t, W * W);
    for (long long i = 0; i <= N; i++) {
        C[i * W] = 1;
        for (long long k = 1; k <= i; k++) {
            C[i * W + k] = C[(i - 1) * W + k - 1] + (k <= i - 1 ? C[(i - 1) * W + k] : (seq_t)0);
        }
    }
    seq_t *f = mem_new(seq_t, nn + 1);
    seq_t *g = mem_new(seq_t, nn + 1);
    f[0] = 1;
    for (long long i = 0; i < j; i++) {
        for (long long P = 0; P <= nn; P++) g[P] = 0;
        for (long long P = 0; P <= nn; P++) {
            if (f[P] == 0) continue;
            for (long long s = 1; P + s <= nn; s++) {
                seq_t w = C[(N - P - 1) * W + (s - 1)] * C[(P + s - 1) * W + (s - 1)];
                g[P + s] += f[P] * w;
            }
        }
        seq_t *t = f; f = g; g = t;
    }
    seq_t res = 0;
    for (long long P = 0; P <= nn; P++) {
        long long c = N - 2 * P;
        if (c < 1) continue;
        res += f[P] * C[(c + P - 1) * W + (c - 1)];
    }
    mem_free(C);
    mem_free(f);
    mem_free(g);
    return res;
}
