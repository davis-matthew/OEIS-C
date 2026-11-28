/*
 * A203906  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of A203905.
 * https://oeis.org/A203906
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabf, sign
 * Formula:   A203905 here is M(i,j) = Sum_{k=1..min(i,j)} s(i-k+1)*s(j-k+1)
 *            with s(1)=s(3)=1 and all other s(k)=0. So M(i,i)=1 for i<=2 and
 *            2 for i>=3, M(i,i+2)=M(i+2,i)=1, and every other entry is 0. The
 *            n-th principal submatrix splits into two tridiagonal blocks, one
 *            for odd indices (size ceil(n/2)) and one...
 * Range:     i8 n <= 31, i16 n <= 57, i32 n <= 57, i64 n <= 57, i128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* fills out[0..m] (ascending powers) with P_m */
static void A203906_block(long long m, seq_t *out) {
    seq_t *p0 = mem_new(seq_t, m + 2);
    seq_t *p1 = mem_new(seq_t, m + 2);
    seq_t *p2 = mem_new(seq_t, m + 2);
    long long i, k;
    p0[0] = 1;                       /* P_0 */
    if (m == 0) {
        out[0] = 1;
        mem_free(p0); mem_free(p1); mem_free(p2);
        return;
    }
    p1[0] = -1; p1[1] = 1;           /* P_1 = x - 1 */
    for (k = 2; k <= m; k++) {
        for (i = 0; i <= k; i++) {
            seq_t v = 0;
            if (i >= 1) v += p1[i - 1];
            if (i <= k - 1) v -= p1[i] * 2;
            if (i <= k - 2) v -= p0[i];
            p2[i] = v;
        }
        {
            seq_t *t = p0; p0 = p1; p1 = p2; p2 = t;
        }
        for (i = 0; i <= m + 1; i++) p2[i] = 0;
    }
    for (i = 0; i <= m; i++) out[i] = p1[i];
    mem_free(p0); mem_free(p1); mem_free(p2);
}

seq_t a(idx_t n) {
    idx_t N = 1;
    /* row N has N+1 terms; rows 1..N contain N(N+3)/2 terms */
    while (N * (N + 3) / 2 < n) N++;
    idx_t before = (N - 1) * (N + 2) / 2;
    long long p = (long long)(n - before - 1);   /* 0..N, coefficient of x^(N-p) */
    long long NN = (long long)N;
    long long m1 = (NN + 1) / 2, m2 = NN / 2;

    seq_t *A = mem_new(seq_t, m1 + 1);
    seq_t *B = mem_new(seq_t, m2 + 1);
    A203906_block(m1, A);
    A203906_block(m2, B);

    long long deg = NN - p;
    seq_t res = 0;
    long long i;
    for (i = 0; i <= m1; i++) {
        long long j = deg - i;
        if (j >= 0 && j <= m2) res += A[i] * B[j];
    }
    mem_free(A);
    mem_free(B);
    return res;
}
