/*
 * A331955  Triangle T(n,k) of number of chains of length k in partitions of
 *          an n-set ordered by refinement.
 * https://oeis.org/A331955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k-1..n-1} Stirling2(n,j)*T(j,k-1), 2<=k<=n;
 *            T(n,1)=Bell(n) (n>=1); T(n,0)=0^n; a(n) is T read by rows
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 59, u64 n <= 126,
 *            u128 n <= 287, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;
    size_t w = (size_t)r + 1;

    seq_t *S = mem_new(seq_t, w * w);
    seq_t *T = mem_new(seq_t, w * w);

    S[0] = 1;
    for (size_t i = 1; i < w; i++)
        for (size_t j = 1; j <= i; j++)
            S[i * w + j] = (seq_t)j * S[(i - 1) * w + j] + S[(i - 1) * w + j - 1];

    for (size_t m = 0; m < w; m++) {
        T[m * w + 0] = (m == 0) ? 1 : 0;
        if (w > 1) {
            seq_t b = 0;
            if (m >= 1)
                for (size_t j = 1; j <= m; j++)
                    b += S[m * w + j];
            T[m * w + 1] = b;
        }
    }
    for (size_t kk = 2; kk < w; kk++) {
        for (size_t m = kk; m < w; m++) {
            seq_t s = 0;
            for (size_t j = kk - 1; j < m; j++)
                s += S[m * w + j] * T[j * w + kk - 1];
            T[m * w + kk] = s;
        }
    }

    seq_t res = T[(size_t)r * w + (size_t)k];
    mem_free(S);
    mem_free(T);
    return res;
}
