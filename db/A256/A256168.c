/*
 * A256168  Coefficients in asymptotic expansion of sequence A052186.
 * https://oeis.org/A256168
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} d(k)*S2(n-1,k-1) for n>=1, a(0)=1, where S2
 *            is Stirling numbers of the second kind, d(0)=1, d(k) = -(2/k)*(
 *            Sum_{j=1..k} A052186(j)*d(k-j) + Sum_{j=0..k-1}
 *            A052186(j)*d(k-1-j) ), and A052186(0)=1, A052186(1)=0,
 *            A052186(n) = (n-2)*A052186(n-1) + Sum_{k=0..n-1}
 *            A052186(k)*A05218...
 * Range:     i8 n <= 5, i16 n <= 7, i32 n <= 11, i64 n <= 19, i128 n <= 31,
 *            big any n
 * Validated: full, pass, 395 terms through n = 394 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    idx_t N = n;
    seq_t *A = mem_new(seq_t, N + 2);
    seq_t *D = mem_new(seq_t, N + 2);
    seq_t *S = mem_new(seq_t, N + 2);

    /* A052186 terms */
    A[0] = (seq_t)1;
    A[1] = (seq_t)0;
    for (idx_t i = 2; i <= N; ++i) {
        seq_t term = (seq_t)(i - 2) * A[i - 1];
        seq_t sum1 = 0, sum2 = 0;
        for (idx_t k = 0; k <= i - 1; ++k)
            sum1 += A[k] * A[i - 1 - k];
        for (idx_t k = 0; k <= i - 2; ++k)
            sum2 += A[k] * A[i - 2 - k];
        A[i] = term + sum1 + sum2;
    }

    /* d coefficients in the (n-k)! basis */
    D[0] = (seq_t)1;
    for (idx_t k = 1; k <= N; ++k) {
        seq_t sum = 0;
        for (idx_t j = 1; j <= k; ++j)
            sum += A[j] * D[k - j];
        for (idx_t j = 0; j <= k - 1; ++j)
            sum += A[j] * D[k - 1 - j];
        D[k] = (seq_t)(-2) * sum / (seq_t)k;
    }

    /* Stirling numbers of the second kind, row N-1 */
    S[0] = (seq_t)1;
    for (idx_t r = 1; r + 1 <= N; ++r) {
        for (idx_t k = r; k >= 1; --k)
            S[k] = (seq_t)k * S[k] + S[k - 1];
        S[0] = (seq_t)0;
    }

    seq_t res = 0;
    for (idx_t k = 1; k <= N; ++k)
        res += D[k] * S[k - 1];

    mem_free(A);
    mem_free(D);
    mem_free(S);
    return res;
}
