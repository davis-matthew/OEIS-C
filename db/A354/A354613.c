/*
 * A354613  Expansion of e.g.f. 1/(2 - (1 + x)^x).
 * https://oeis.org/A354613
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} A007113(k)*binomial(n,k)*a(n-k), a(0) = 1;
 *            A007113 e.g.f. (1+x)^x
 * Range:     i8 n <= 4, i16 n <= 7, i32 n <= 11, i64 n <= 18, i128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n + 1;
    seq_t *stir = mem_new(seq_t, N * N);
    seq_t *fact = mem_new(seq_t, N);
    seq_t *b = mem_new(seq_t, N);
    seq_t *r = mem_new(seq_t, N);

    stir[0] = 1;
    for (size_t i = 1; i < N; i++)
        for (size_t j = 1; j <= i; j++)
            stir[i * N + j] = stir[(i - 1) * N + j - 1] - (seq_t)(i - 1) * stir[(i - 1) * N + j];
    fact[0] = 1;
    for (size_t k = 1; k < N; k++) fact[k] = fact[k - 1] * (seq_t)k;

    for (size_t m = 0; m < N; m++) {
        seq_t s = 0;
        for (size_t k = 0; k <= m / 2; k++)
            s += binomial((idx_t)m, (idx_t)k) * fact[k] * stir[(m - k) * N + k];
        b[m] = s;
    }

    r[0] = 1;
    for (size_t m = 1; m < N; m++) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; k++)
            s += b[k] * binomial((idx_t)m, (idx_t)k) * r[m - k];
        r[m] = s;
    }
    seq_t res = r[N - 1];
    mem_free(stir);
    mem_free(fact);
    mem_free(b);
    mem_free(r);
    return res;
}
