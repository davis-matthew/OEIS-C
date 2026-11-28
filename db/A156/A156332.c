/*
 * A156332  Numerator of Euler(n, 5/12).
 * https://oeis.org/A156332
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = numerator of Euler(n,5/12) = N/gcd(N,12^n), where N =
 *            (-1)^n * Sum_{k even} binomial(n,k)*E_k*6^k, E_k = Euler secant
 *            numbers (E_0=1, Sum_{i=0}^{m/2} binomial(m,2i)*E_{2i}=0 for even
 *            m>=2)
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 7, i64 n <= 13, i128 n <= 24,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t A156332_a(idx_t n)
{
    seq_t *E = mem_new(seq_t, (size_t)n + 2);
    E[0] = 1;
    for (idx_t m = 2; m <= n; m += 2) {
        seq_t s = 0;
        for (idx_t i = 0; i < m / 2; ++i)
            s += binomial(m, 2 * i) * E[2 * i];
        E[m] = -s;
    }
    seq_t N = 0;
    seq_t p6 = 1;
    for (idx_t k = 0; k <= n; ++k) {
        if ((k & 1) == 0)
            N += binomial(n, k) * E[k] * p6;
        p6 *= 6;
    }
    mem_free(E);
    if (n & 1) N = -N;
    if (N == 0) return N;
    for (idx_t i = 0; i < 2 * n && N % 2 == 0; ++i) N /= 2;
    for (idx_t i = 0; i < n && N % 3 == 0; ++i) N /= 3;
    return N;
}

seq_t a(idx_t n)
{
    return A156332_a(n);
}
