/*
 * A132880  a(n) = A000123( A000975(n-1) ) for n>=1 with a(0)=1, where
 *          A000123(n) = number of partitions of 2n into powers of 2 and
 *          A000975(n) = n-th number without consecutive equal binary digits.
 * https://oeis.org/A132880
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000123((2^(n+1) + (-1)^n - 3)/6), where A000123(m) =
 *            number of partitions of 2m into powers of 2. Computed by a digit
 *            DP over polynomial difference tables
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 14, u128 n <= 19,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Partitions of N into powers of 2 (parts <= 2^k, N = r + t*2^k) is a polynomial
   in t of degree k; track it by forward differences d[0..k] (Newton basis). */
static seq_t A132880_binpart(idx_t N)
{
    int K = 0;
    { idx_t t = N; while (t) { K++; t >>= 1; } }
    if (K == 0) return (seq_t)1;

    int W = K + 2;
    int H = 2 * K + 3;
    seq_t *C = mem_new(seq_t, (size_t)H * W);
    seq_t *d = mem_new(seq_t, (size_t)W);
    seq_t *v = mem_new(seq_t, (size_t)W);
    seq_t *nd = mem_new(seq_t, (size_t)W);

    for (int x = 0; x < H; x++) {
        C[x * W + 0] = (seq_t)1;
        for (int j = 1; j < W; j++) {
            if (x == 0) C[x * W + j] = (seq_t)0;
            else C[x * W + j] = C[(x - 1) * W + j - 1] + C[(x - 1) * W + j];
        }
    }

    d[0] = (seq_t)1;
    for (int k = 1; k <= K; k++) {
        int b = (int)((N >> (k - 1)) & 1);
        for (int t = 0; t <= k; t++) {
            int x = 2 * t + b;
            seq_t g = (seq_t)0;
            for (int j = 0; j <= k - 1; j++)
                g += d[j] * C[x * W + j];
            if (t == 0) v[t] = g;
            else v[t] = v[t - 1] + g;
        }
        /* forward differences at 0 */
        for (int t = 0; t <= k; t++) nd[t] = v[t];
        for (int j = 1; j <= k; j++) {
            for (int t = k; t >= j; t--)
                nd[t] = nd[t] - nd[t - 1];
        }
        for (int t = 0; t <= k; t++) d[t] = nd[t];
    }
    seq_t res = d[0];
    mem_free(C); mem_free(d); mem_free(v); mem_free(nd);
    return res;
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)1;
    /* N = 2m = (2^(n+1) + (-1)^n - 3)/3 */
    idx_t p = ((idx_t)1) << (n + 1);
    idx_t N;
    if (n & 1) N = (p - 4) / 3;
    else N = (p - 2) / 3;
    return A132880_binpart(N);
}
