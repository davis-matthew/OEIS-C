/*
 * A105622  Row sums of triangle A105620.
 * https://oeis.org/A105622
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} S(n,k), where S = A105620 = T^(-1/2), T =
 *            A105615: T(n,n) = 1, T(n,k) = 2*(k+1)*T(n,k+1) +
 *            Sum_{j=1..n-k-1} T(j,0)*T(n,j+k+1); U = T^-1 (unit lower
 *            triangular), and S is solved row by row from S*S = U: S(n,n) =
 *            1, S(n,k) = (U(n,k) - Sum_{j=k+1..n-1} S(n,j)*S(j,k)) / 2
 * Range:     i8 n <= 4, i16 n <= 6, i32 n <= 10, i64 n <= 17, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

/* Intermediate values (e.g. T(n,0) = A000698(n+1)) can be much larger than
   the final result, so native builds use a 128-bit working type. */
#ifdef __cplusplus
typedef seq_t A105622_wk_t;
#else
typedef __int128 A105622_wk_t;
#endif

static seq_t A105622_a_impl(idx_t n)
{
    size_t N = (size_t)n + 1;
    A105622_wk_t *T  = mem_new(A105622_wk_t, N * N);
    A105622_wk_t *Ti = mem_new(A105622_wk_t, N * N);
    A105622_wk_t *S  = mem_new(A105622_wk_t, N * N);
    size_t r, k, j, c;

    /* T = A105615 via its recurrence */
    for (r = 0; r < N; r++) {
        T[r * N + r] = 1;
        for (c = r; c-- > 0;) {
            A105622_wk_t sum = 0;
            for (j = 1; j + c + 1 <= r; j++)
                sum += T[j * N + 0] * T[r * N + j + c + 1];
            T[r * N + c] = T[r * N + c + 1] * (A105622_wk_t)(long long)(2 * (c + 1)) + sum;
        }
    }

    /* Ti = T^-1 (unit lower triangular) */
    for (r = 0; r < N; r++) {
        Ti[r * N + r] = 1;
        for (c = 0; c < r; c++) {
            A105622_wk_t sum = 0;
            for (k = c; k < r; k++)
                sum += T[r * N + k] * Ti[k * N + c];
            Ti[r * N + c] = -sum;
        }
    }

    /* S with S*S = Ti */
    for (r = 0; r < N; r++) {
        S[r * N + r] = 1;
        for (c = r; c-- > 0;) {
            A105622_wk_t sum = Ti[r * N + c];
            for (k = c + 1; k < r; k++)
                sum -= S[r * N + k] * S[k * N + c];
            S[r * N + c] = sum / 2;
        }
    }

    A105622_wk_t total = 0;
    for (c = 0; c < N; c++)
        total += S[(size_t)n * N + c];

    mem_free(T);
    mem_free(Ti);
    mem_free(S);
    return (seq_t)total;
}

seq_t a(idx_t n)
{
    return A105622_a_impl(n);
}
