/*
 * A023988  Duplicate of A023819.
 * https://oeis.org/A023988
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A022559(3n) - A022559(2n) - A022559(n), i.e. the sum over
 *            primes p <= 3n and k >= 1 of floor(3n/p^k) - floor(2n/p^k) -
 *            floor(n/p^k) (Omega(C(3n,n))); computed with a sieve
 * Range:     i8 n <= 28, i16 n <= 28, i32 n <= 28, i64 n <= 28, i128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static seq_t A023988_a(idx_t n)
{
    if (n == 0) return 0;
    idx_t n3 = 3 * n, n2 = 2 * n;
    unsigned char *sv = (unsigned char *)calloc((size_t)n3 + 1, 1);
    if (!sv) return 0;
    idx_t i, j;
    for (i = 2; i * i <= n3; ++i)
        if (!sv[i])
            for (j = i * i; j <= n3; j += i) sv[j] = 1;
    seq_t result = 0;
    for (i = 2; i <= n3; ++i) {
        if (sv[i]) continue;
        idx_t pw = i;
        for (;;) {
            result += (seq_t)(n3 / pw - n2 / pw - n / pw);
            if (pw > n3 / i) break;
            pw *= i;
        }
    }
    free(sv);
    return result;
}

seq_t a(idx_t n)
{
    return A023988_a(n);
}
