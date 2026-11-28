/*
 * A048621  a(n) = A001222(A001405(n)).
 * https://oeis.org/A048621
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = bigomega(binomial(n, floor(n/2))), computed as the sum
 *            over primes p <= n of the exponent of p in the binomial
 *            (Legendre's formula)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n < 2) return 0;
    uint64_t N = (uint64_t)n;
    uint64_t k = N / 2, m = N - k;
    unsigned char *comp = (unsigned char *)calloc((size_t)N + 1, 1);
    if (!comp) return 0;
    uint64_t total = 0;
    for (uint64_t p = 2; p <= N; p++) {
        if (comp[p]) continue;
        for (uint64_t j = p * p; p <= N / p && j <= N; j += p) comp[j] = 1;
        uint64_t q = p;
        while (1) {
            total += N / q - k / q - m / q;
            if (q > N / p) break;
            q *= p;
        }
    }
    free(comp);
    return (seq_t)total;
}
