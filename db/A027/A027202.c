/*
 * A027202  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026714.
 * https://oeis.org/A027202
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), T = A026714
 *            (T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k),
 *            plus T(n-2,k-1) if k in {floor((n-1)/2), floor(n/2),
 *            floor((n+2)/2)})
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t W = N + 1;
    seq_t *T = mem_new(seq_t, W * W);
    T[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        T[i * W + 0] = (seq_t)1;
        T[i * W + i] = (seq_t)1;
        if (i < 2) continue;
        size_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        for (size_t j = 1; j < i; ++j) {
            seq_t v = T[(i - 1) * W + j - 1] + T[(i - 1) * W + j];
            if (j == h1 || j == h2 || j == h3)
                v += T[(i - 2) * W + j - 1];
            T[i * W + j] = v;
        }
    }
    seq_t s = (seq_t)0;
    for (size_t k = 0; k < N; ++k)
        s += T[N * W + k] * T[N * W + k + 1];
    mem_free(T);
    return s;
}
