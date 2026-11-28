/*
 * A165490  Triangle read by rows, A084938 * A165489 diagonalized as an
 *          infinite lower triangular matrix.
 * https://oeis.org/A165490
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,c) = A084938(r,c) * E(c), where n = r(r+1)/2 + c,
 *            E(0) = 1, E(c) = S(c-1) for c >= 1, and S(r) = Sum_{k=0..r}
 *            A084938(r,k)*E(k) (row sums = A165489)
 * Range:     u8 n <= 28, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0, cum = 0;
    while (cum + r + 1 <= n) { cum += r + 1; ++r; }
    idx_t c = n - cum;

    idx_t w = r + 1;
    seq_t *A = mem_new(seq_t, (size_t)(w * w));
    seq_t *E = mem_new(seq_t, (size_t)w);
    seq_t *F = mem_new(seq_t, (size_t)w);
    F[0] = 1;
    for (idx_t j = 1; j < w; ++j) F[j] = F[j - 1] * (seq_t)j;

    seq_t prevS = 0;
    for (idx_t m = 0; m <= r; ++m) {
        E[m] = (m == 0) ? (seq_t)1 : prevS;
        if (m == 0) {
            A[0] = 1;
        } else {
            A[m * w + 0] = 0;
            A[m * w + m] = 1;
            for (idx_t k = 1; k < m; ++k) {
                seq_t sum = 0;
                for (idx_t j = 0; j <= m - k; ++j)
                    sum += F[j] * A[(m - j - 1) * w + (k - 1)];
                A[m * w + k] = sum;
            }
        }
        seq_t s = 0;
        for (idx_t k = 0; k <= m; ++k) s += A[m * w + k] * E[k];
        prevS = s;
    }
    seq_t res = A[r * w + c] * E[c];
    mem_free(A);
    mem_free(E);
    mem_free(F);
    return res;
}
