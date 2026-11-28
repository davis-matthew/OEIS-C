/*
 * A027201  a(n) = self-convolution of row n of array T given by A026714.
 * https://oeis.org/A027201
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), where T is A026714 (rows
 *            from n=0): T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k)
 *            (+T(n-2,k-1) if k in {floor((n-1)/2), floor(n/2),
 *            floor((n+2)/2)})
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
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
            if (j == h1 || j == h2 || j == h3) v += T[(i - 2) * W + j - 1];
            T[i * W + j] = v;
        }
    }
    seq_t s = (seq_t)0;
    for (size_t k = 0; k <= N; ++k)
        s += T[N * W + k] * T[N * W + (N - k)];
    mem_free(T);
    return s;
}
