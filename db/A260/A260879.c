/*
 * A260879  Coefficients in asymptotic expansion of sequence A229741.
 * https://oeis.org/A260879
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(m) = Sum_{k=1..m} d(k)*Stirling2(m-1,k-1) for m >=
 *            1, where Sum_{k>=0} d(k)*x^k = 1/(1 - 2*x*A(x)) and A(x) = Sum
 *            A229741(n)*x^n. (Bender's theorem: A229741(n) ~ Sum_k
 *            d(k)*(n-k)!, and (n-k)!/n! = 1/(n)_k = Sum_{m>=k}
 *            Stirling2(m-1,k-1)/n^m.)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 111 terms through n = 110 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    size_t N = (size_t)n;
    seq_t *A = mem_new(seq_t, N + 1);   /* A229741(0..n-1) */
    seq_t *d = mem_new(seq_t, N + 1);   /* d(0..n) */
    seq_t *S = mem_new(seq_t, N + 1);   /* Stirling2 row */

    /* A229741: A(0)=1; A(i) = i! + Sum_{j=0..i-1} A(j)*A(i-1-j) */
    seq_t fact = (seq_t)1;
    A[0] = (seq_t)1;
    for (size_t i = 1; i < N; ++i) {
        fact *= (seq_t)i;
        seq_t s = (seq_t)0;
        for (size_t j = 0; j < i; ++j) s += A[j] * A[i - 1 - j];
        A[i] = fact + s;
    }

    /* d = 1/(1 - B), B(x) = 2x A(x): b_j = 2*A(j-1) */
    d[0] = (seq_t)1;
    for (size_t k = 1; k <= N; ++k) {
        seq_t s = (seq_t)0;
        for (size_t j = 1; j <= k; ++j) s += (seq_t)2 * A[j - 1] * d[k - j];
        d[k] = s;
    }

    /* Stirling2 row m = n-1 */
    S[0] = (seq_t)1;
    for (size_t m = 1; m < N; ++m) {
        for (size_t j = m; j >= 1; --j)
            S[j] = (seq_t)j * S[j] + S[j - 1];
        S[0] = (seq_t)0;
    }

    seq_t r = (seq_t)0;
    for (size_t k = 1; k <= N; ++k) r += d[k] * S[k - 1];

    mem_free(A);
    mem_free(d);
    mem_free(S);
    return r;
}
