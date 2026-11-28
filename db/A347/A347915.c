/*
 * A347915  Expansion of e.g.f. Product_{k>=1} (1 + x^k)^exp(x).
 * https://oeis.org/A347915
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} b(k)*binomial(n-1,k-1)*a(n-k),
 *            where b(k) = A354507(k) = Sum_{j=1..k}
 *            c(j)*binomial(k,j)*(j-1)!, c(j) = Sum_{d|j} (-1)^(j/d+1)*d
 *            (e.g.f. exp(exp(x)*Sum_{k>=1} x^k/(k*(1-x^(2k)))))
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n + 1;
    seq_t *C = mem_new(seq_t, N * N);
    seq_t *fact = mem_new(seq_t, N);
    seq_t *c = mem_new(seq_t, N);
    seq_t *b = mem_new(seq_t, N);
    seq_t *r = mem_new(seq_t, N);

    for (size_t i = 0; i < N; ++i) {
        C[i * N] = (seq_t)1;
        for (size_t j = 1; j <= i; ++j) {
            seq_t v = C[(i - 1) * N + (j - 1)];
            if (j <= i - 1) v += C[(i - 1) * N + j];
            C[i * N + j] = v;
        }
    }
    fact[0] = (seq_t)1;
    for (size_t i = 1; i < N; ++i) fact[i] = fact[i - 1] * (seq_t)i;

    /* c[j] = sum_{d|j} (-1)^(j/d+1) d : add d when j/d odd, subtract when even */
    for (size_t d = 1; d < N; ++d) {
        for (size_t j = d; j < N; j += d) {
            if (((j / d) & 1) != 0) c[j] += (seq_t)d;
        }
    }
    for (size_t d = 1; d < N; ++d) {
        for (size_t j = d; j < N; j += d) {
            if (((j / d) & 1) == 0) c[j] -= (seq_t)d;
        }
    }

    for (size_t k = 1; k < N; ++k) {
        seq_t s = 0;
        for (size_t j = 1; j <= k; ++j) {
            s += c[j] * C[k * N + j] * fact[j - 1];
        }
        b[k] = s;
    }

    r[0] = (seq_t)1;
    for (size_t m = 1; m < N; ++m) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; ++k) {
            s += b[k] * C[(m - 1) * N + (k - 1)] * r[m - k];
        }
        r[m] = s;
    }
    seq_t res = r[n];

    mem_free(C);
    mem_free(fact);
    mem_free(c);
    mem_free(b);
    mem_free(r);
    return res;
}
