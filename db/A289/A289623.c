/*
 * A289623  a(n) = A055396(A048673(n)).
 * https://oeis.org/A289623
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A055396(A048673(n)); A048673(n) = (A003961(n)+1)/2,
 *            A055396(m) = index of smallest prime factor of m (0 for m=1)
 * Range:     u8 n <= 191, u16 n <= 12287, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

static uint64_t A289623_A048673(uint64_t n)
{
    if (n == 1)
        return 1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(n, primes, exps, &cnt);
    uint64_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]);
        for (uint64_t k = 0; k < exps[i]; ++k)
            prod *= np;
    }
    return (prod + 1) / 2;
}

static uint64_t A289623_A055396(uint64_t m)
{
    if (m <= 1)
        return 0;
    uint64_t spf = m;
    if (m % 2 == 0) {
        spf = 2;
    } else {
        for (uint64_t d = 3; d * d <= m; d += 2) {
            if (m % d == 0) {
                spf = d;
                break;
            }
        }
    }
    /* index of spf among primes: count primes <= spf via sieve */
    size_t lim = (size_t)spf;
    unsigned char *s = (unsigned char *)malloc(lim + 1);
    if (!s)
        return 0;
    for (size_t i = 0; i <= lim; ++i)
        s[i] = 1;
    s[0] = 0;
    if (lim >= 1)
        s[1] = 0;
    for (size_t i = 2; i * i <= lim; ++i)
        if (s[i])
            for (size_t j = i * i; j <= lim; j += i)
                s[j] = 0;
    uint64_t c = 0;
    for (size_t i = 2; i <= lim; ++i)
        c += s[i];
    free(s);
    return c;
}

seq_t a(idx_t n)
{
    uint64_t m = A289623_A048673((uint64_t)n);
    return (seq_t)A289623_A055396(m);
}
