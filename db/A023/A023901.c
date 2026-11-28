/*
 * A023901  Derivative of log of A002126.
 * https://oeis.org/A023901
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   x*A'(x)/A(x) = Sum_{n>=1} a(n)*x^n where A(x) = Sum_{n>=0}
 *            A002126(n)*x^n; equivalently a(n) = n*A002126(n) -
 *            Sum_{k=1..n-1} a(k)*A002126(n-k)
 * Range:     i8 n <= 20, i16 n <= 52, i32 n <= 53, i64 n <= 53, i128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    bool *s = (bool *)malloc(N + 1);
    long long *A = (long long *)malloc((N + 1) * sizeof(long long));
    for (size_t i = 0; i <= N; i++) s[i] = true;
    s[0] = true;
    if (N >= 1) s[1] = false;
    for (size_t i = 2; i * i <= N; i++) {
        if (s[i]) {
            for (size_t j = i * i; j <= N; j += i) s[j] = false;
        }
    }
    for (size_t m = 0; m <= N; m++) {
        long long c = 0;
        for (size_t i = 0; i <= m; i++) {
            if (s[i] && s[m - i]) c++;
        }
        A[m] = c;
    }
    seq_t *b = mem_new(seq_t, N + 1);
    for (size_t m = 1; m <= N; m++) {
        seq_t v = (seq_t)m * (seq_t)A[m];
        for (size_t k = 1; k < m; k++) {
            v -= b[k] * (seq_t)A[m - k];
        }
        b[m] = v;
    }
    seq_t res = b[N];
    mem_free(b);
    free(A);
    free(s);
    return res;
}
