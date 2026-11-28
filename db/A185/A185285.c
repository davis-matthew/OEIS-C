/*
 * A185285  Triangle T(n,k), read by rows, given by (0, 2, 3, 4, 6, 6, 9, 8,
 *          12, 10, 15, ...) DELTA (1, 0, 1, 0, 1, 0, 1, 0, 1, 0, ...) where
 *          DELTA is the operator defined in A084938.
 * https://oeis.org/A185285
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Bell transform of x(m)=A004123(m+1): T(0,0)=1, T(n,0)=0 for n>0,
 *            T(n,k) = Sum_{i=1..n-k+1} binomial(n-1,i-1)*x(i-1)*T(n-i,k-1),
 *            with x(0)=1, x(m) = 2*Sum_{j<m} binomial(m,j)*x(j). a(n) is the
 *            triangle read by rows
 * Range:     u8 n <= 15, u16 n <= 28, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0, cum = 0;
    while (cum + r + 1 <= n) { cum += r + 1; r++; }
    idx_t c = n - cum;
    size_t R = (size_t)r + 1;

    seq_t *C = mem_new(seq_t, (R + 1) * (R + 1));
    seq_t *x = mem_new(seq_t, R + 1);
    seq_t *T = mem_new(seq_t, (R + 1) * (R + 1));
    size_t W = R + 1;

    for (size_t i = 0; i <= R; i++) {
        C[i * W] = 1;
        for (size_t j = 1; j <= i; j++)
            C[i * W + j] = C[(i - 1) * W + j - 1] + (j <= i - 1 ? C[(i - 1) * W + j] : (seq_t)0);
    }
    x[0] = 1;
    for (size_t m = 1; m <= R; m++) {
        seq_t s = 0;
        for (size_t j = 0; j < m; j++) s += C[m * W + j] * x[j];
        x[m] = 2 * s;
    }

    T[0] = 1;
    for (size_t nn = 1; nn <= (size_t)r; nn++) {
        for (size_t k = 1; k <= nn; k++) {
            seq_t s = 0;
            for (size_t i = 1; i <= nn - k + 1; i++)
                s += C[(nn - 1) * W + (i - 1)] * x[i - 1] * T[(nn - i) * W + (k - 1)];
            T[nn * W + k] = s;
        }
    }
    seq_t res = T[(size_t)r * W + (size_t)c];
    mem_free(C);
    mem_free(x);
    mem_free(T);
    return res;
}
