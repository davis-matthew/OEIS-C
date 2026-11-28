/*
 * A346250  Sum of -A252748 and its Dirichlet inverse.
 * https://oeis.org/A346250
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = -A252748(n) - A(n), where A is the Dirichlet inverse of
 *            A252748 (A346248(n) = A252748(n) + A(n), a(n) = A346248(n) -
 *            2*A252748(n)... computed directly via the Dirichlet inverse
 *            recurrence A(1) = -1, A(n) = Sum_{d|n, d>1} A252748(d)*A(n/d))
 * Range:     i8 n <= 79, i16 n <= 575, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A003961_a(idx_t n) {
    seq_t result = 1;
    uint64_t m = n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)q;
            }
        }
    }
    if (m > 1) {
        result *= (seq_t)next_prime(m);
    }
    return result;
}

static seq_t A252748_a(idx_t n) {
    return A003961_a(n) - (seq_t)2 * (seq_t)n;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *g = mem_new(seq_t, N + 1);
    seq_t *S = mem_new(seq_t, N + 1);
    for (size_t d = 1; d <= N; d++) f[d] = A252748_a((idx_t)d);
    for (size_t m = 1; m <= N; m++) {
        if (m == 1) g[1] = -1;
        else g[m] = S[m];
        for (size_t k = 2 * m; k <= N; k += m) {
            S[k] += f[k / m] * g[m];
        }
    }
    seq_t res = -f[N] - g[N];
    mem_free(f);
    mem_free(g);
    mem_free(S);
    return res;
}
