/*
 * A160185  Triangle read by rows, (1 / ((-1)*A129184 * A007318 + I)) - I, I =
 *          Identity matrix.
 * https://oeis.org/A160185
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k) + Sum_{j=k+1..n} C(n,j)*T(j-1,k), 0<=k<=n; a(m)
 *            = T(r,k) with m = r*(r+1)/2 + k
 * Range:     u8 n <= 20, u16 n <= 44, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = 0;
    while ((idx_t)((r + 1) * (r + 2) / 2) <= n) r++;
    size_t k = (size_t)(n - (idx_t)(r * (r + 1) / 2));
    size_t w = r + 1;
    seq_t *C = mem_new(seq_t, w * w);
    seq_t *T = mem_new(seq_t, w * w);
    size_t i, j, c;
    for (i = 0; i <= r; i++) {
        C[i * w] = 1;
        for (j = 1; j <= i; j++)
            C[i * w + j] = C[(i - 1) * w + j - 1] + (j <= i - 1 ? C[(i - 1) * w + j] : (seq_t)0);
    }
    for (i = 0; i <= r; i++) {
        for (c = 0; c <= i; c++) {
            seq_t v = C[i * w + c];
            for (j = c + 1; j <= i; j++)
                v += C[i * w + j] * T[(j - 1) * w + c];
            T[i * w + c] = v;
        }
    }
    seq_t res = T[r * w + k];
    mem_free(C);
    mem_free(T);
    return res;
}
