/*
 * A389945  G.f. A(x) satisfies A(x) = 1 + x*(1-x^3)^3*A(x)^3.
 * https://oeis.org/A389945
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [x^(n-1)] (1-x^3)^3*A(x)^3 for n>=1, a(0) = 1, i.e. A(x)
 *            = 1 + x*(1-x^3)^3*A(x)^3 (computed by power-series recurrence)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 26, u128 n <= 50,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *A = mem_new(seq_t, N + 1);
    seq_t *B = mem_new(seq_t, N + 1);
    seq_t *C = mem_new(seq_t, N + 1);
    size_t m, i;
    seq_t res;
    for (m = 0; m <= N; m++) {
        if (m == 0) {
            A[0] = 1;
        } else {
            seq_t pos = C[m - 1];
            seq_t neg = 0;
            if (m >= 4) neg += (seq_t)3 * C[m - 4];
            if (m >= 7) pos += (seq_t)3 * C[m - 7];
            if (m >= 10) neg += C[m - 10];
            A[m] = pos - neg;
        }
        {
            seq_t s = 0;
            for (i = 0; i <= m; i++) s += A[i] * A[m - i];
            B[m] = s;
        }
        {
            seq_t s = 0;
            for (i = 0; i <= m; i++) s += B[i] * A[m - i];
            C[m] = s;
        }
    }
    res = A[N];
    mem_free(A);
    mem_free(B);
    mem_free(C);
    return res;
}
