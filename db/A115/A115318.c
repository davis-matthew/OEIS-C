/*
 * A115318  Inverse of A115316.
 * https://oeis.org/A115318
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   inverse of A115316 (primes in order at positions 3k-1; 1 and
 *            composites in order elsewhere). a(1)=1; for prime n=prime(k),
 *            a(n)=3k-1; otherwise j=n-pi(n), a(n)=j+floor(j/2)
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    size_t N = (size_t)n;
    unsigned char *comp = (unsigned char *)calloc(N + 2, 1);
    if (!comp)
        abort();
    uint64_t pi = 0;
    for (size_t i = 2; i <= N; ++i) {
        if (!comp[i]) {
            ++pi;
            for (size_t j = i * i; j <= N && i <= N / i; j += i)
                comp[j] = 1;
        }
    }
    bool prime = (N >= 2) && !comp[N];
    free(comp);
    if (prime)
        return (seq_t)(3 * pi - 1);
    uint64_t j = (uint64_t)n - pi;
    return (seq_t)(j + j / 2);
}
