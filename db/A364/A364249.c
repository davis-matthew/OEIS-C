/*
 * A364249  Dirichlet inverse of A359374.
 * https://oeis.org/A364249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} A359374(n/d) * a(d); A359374(n)
 *            = pattern[(n-1) mod 12]. Computed by a divisor sieve
 * Range:     i8 n <= 10367, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static int A359374_f(idx_t k)
{
    static const int pattern[12] = {1, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0};
    return pattern[(size_t)((k - 1) % 12)];
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *v = mem_new(seq_t, N + 1);
    seq_t result;
    for (size_t d = 1; d <= N; d++) {
        if (d == 1) v[1] = 1;
        else v[d] = -v[d];
        for (size_t k = 2; d * k <= N; k++) {
            int f = A359374_f((idx_t)k);
            if (f) v[d * k] += v[d];
        }
    }
    result = v[N];
    mem_free(v);
    return result;
}
