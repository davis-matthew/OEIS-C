/*
 * A062744  Duplicate of A059968.
 * https://oeis.org/A062744
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = binomial(10*n, n)/(9*n+1), computed via prime
 *            factorization (Legendre)
 * Range:     i8 n <= 2, i16 n <= 4, i32 n <= 8, i64 n <= 14, i128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static idx_t a062744_legendre(idx_t N, idx_t p)
{
    idx_t cnt = 0;
    while (N > 0) {
        N /= p;
        cnt += N;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    idx_t M = 10 * n;
    idx_t D = 9 * n + 1;

    bool *comp = (bool *)calloc((size_t)M + 1, sizeof(bool));
    if (!comp) return (seq_t)0;

    for (idx_t i = 2; i * i <= M; ++i) {
        if (!comp[i]) {
            for (idx_t j = i * i; j <= M; j += i)
                comp[j] = true;
        }
    }

    seq_t result = 1;
    for (idx_t p = 2; p <= M; ++p) {
        if (comp[p]) continue;
        idx_t e = a062744_legendre(M, p) - a062744_legendre(D, p) - a062744_legendre(n, p);
        for (idx_t k = 0; k < e; ++k)
            result *= (seq_t)p;
    }

    free(comp);
    return result;
}
