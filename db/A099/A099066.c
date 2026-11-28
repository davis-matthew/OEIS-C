/*
 * A099066  Inverse Euler transform of A000960.
 * https://oeis.org/A099066
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   Euler-transform inverse. With b(m) = A000960(m) (b(0)=1),
 *            sum_{n>=0} b(n) x^n = Product_{k>=1} (1-x^k)^(-c(k)); a(n) =
 *            c(n+1). Computed via n*b(n) = Sum_{k=1..n} s(k)*b(n-k), s(k) =
 *            Sum_{d|k} d*c(d)
 * Range:     i8 n <= 7, i16 n <= 16, i32 n <= 38, i64 n <= 40, i128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A000960_a(idx_t n) {
    seq_t result = (seq_t)n * (seq_t)n;
    for (seq_t divisor = (seq_t)n - 1; divisor > 0; divisor--) {
        seq_t quotient = result / divisor;
        if (result % divisor == 0) {
            quotient--;
        }
        result = quotient * divisor;
    }
    return result;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n + 1;
    seq_t *b = mem_new(seq_t, N + 1);
    seq_t *s = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    b[0] = 1;
    for (size_t m = 1; m <= N; m++) b[m] = A000960_a((idx_t)m);
    for (size_t m = 1; m <= N; m++) {
        seq_t t = (seq_t)m * b[m];
        for (size_t k = 1; k < m; k++) t -= s[k] * b[m - k];
        s[m] = t;
        seq_t r = t;
        for (size_t d = 1; d < m; d++) {
            if (m % d == 0) r -= (seq_t)d * c[d];
        }
        c[m] = r / (seq_t)m;
    }
    seq_t res = c[N];
    mem_free(b);
    mem_free(s);
    mem_free(c);
    return res;
}
