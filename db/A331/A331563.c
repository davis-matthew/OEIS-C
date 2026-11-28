/*
 * A331563  Number of labeled cyclic graphs with n edges and 2n vertices.
 * https://oeis.org/A331563
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(binomial(2n,2), n) - F(n), where F(n) =
 *            A302112(n) is the number of labeled forests on 2n vertices with
 *            n trees (n edges), computed by the DP f[m][j] = Sum_{s}
 *            C(m-1,s-1)*s^(s-2)*f[m-s][j-1], f[0][0] = 1
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 11, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t N = 2 * n;
    idx_t W = N + 1;
    idx_t K = n + 1;

    seq_t tot_seq = (seq_t)N * ((seq_t)N - 1) / 2;
    seq_t total = binomial((idx_t)tot_seq, n);

    seq_t *C = mem_new(seq_t, (size_t)(W * W));
    seq_t *t = mem_new(seq_t, (size_t)W);
    seq_t *f = mem_new(seq_t, (size_t)(W * K));

    for (idx_t i = 0; i <= N; i++) {
        C[i * W] = 1;
        for (idx_t j = 1; j <= i; j++) {
            C[i * W + j] = C[(i - 1) * W + j - 1] + (j <= i - 1 ? C[(i - 1) * W + j] : (seq_t)0);
        }
    }

    /* t[s] = s^(s-2): number of labeled trees on s vertices */
    for (idx_t s = 1; s <= N; s++) {
        if (s <= 2) { t[s] = 1; continue; }
        seq_t r = 1;
        for (idx_t i = 0; i < s - 2; i++) r *= (seq_t)s;
        t[s] = r;
    }

    f[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        for (idx_t j = 1; j <= n && j <= m; j++) {
            seq_t sum = 0;
            for (idx_t s = 1; s + j - 1 <= m; s++) {
                seq_t prev = f[(m - s) * K + (j - 1)];
                if (prev == 0) continue;
                sum += C[(m - 1) * W + (s - 1)] * t[s] * prev;
            }
            f[m * K + j] = sum;
        }
    }

    seq_t forests = f[N * K + n];
    seq_t res = total - forests;

    mem_free(C);
    mem_free(t);
    mem_free(f);
    return res;
}
