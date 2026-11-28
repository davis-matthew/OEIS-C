/*
 * A101633  Main diagonal of array in A101385.
 * https://oeis.org/A101633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n) = Sum_{i,j} F(i*j), where i, j run over the
 *            indices of the Fibonacci numbers F(i), i>=2, in the Zeckendorf
 *            expansion of n (diagonal of A101385)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    uint64_t f[95];
    int idx[96];
    int cnt = 0, k, i, j, maxk;
    uint64_t rem = (uint64_t)n;
    f[0] = 0; f[1] = 1;
    for (k = 2; k <= 93; ++k) f[k] = f[k-1] + f[k-2];

    for (k = 93; k >= 2; --k) {
        if (f[k] <= rem) {
            idx[cnt++] = k;
            rem -= f[k];
        }
    }
    if (cnt == 0) return 0;
    maxk = idx[0];

    int sz = maxk * maxk + 1;
    seq_t *F = mem_new(seq_t, sz + 1);
    F[0] = 0;
    if (sz >= 1) F[1] = 1;
    for (i = 2; i <= sz; ++i) F[i] = F[i-1] + F[i-2];

    seq_t result = 0;
    for (i = 0; i < cnt; ++i)
        for (j = 0; j < cnt; ++j)
            result += F[idx[i] * idx[j]];

    mem_free(F);
    return result;
}
