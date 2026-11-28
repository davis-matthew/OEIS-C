/*
 * A373361  a(n) = gcd(n, A276085(n)), where A276085 is the primorial base
 *          log-function.
 * https://oeis.org/A373361
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, A276085(n)), where A276085 is fully additive with
 *            A276085(p) = A002110(pi(p)-1) = product of primes < p; computed
 *            as gcd(n, A276085(n) mod n)
 * Range:     u8 n <= 1646, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   build_primes_upto, factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"

static uint64_t gcdA373361_u64(uint64_t x, uint64_t y)
{
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static uint64_t mulmodA373361(uint64_t x, uint64_t y, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)x * y) % m);
}

seq_t a(idx_t n)
{
    uint64_t u = (uint64_t)n;
    if (u <= 1)
        return (seq_t)1;

    uint64_t facs[64];
    uint64_t exps[64];
    size_t fcnt = 0;
    factor_u64(u, facs, exps, &fcnt);

    uint64_t max_p = 0;
    for (size_t i = 0; i < fcnt; ++i)
        if (facs[i] > max_p)
            max_p = facs[i];

    uint64_t *plist = NULL;
    size_t pcnt = 0;
    build_primes_upto((idx_t)max_p, &plist, &pcnt);

    uint64_t total = 0; /* A276085(n) mod u */
    for (size_t i = 0; i < fcnt; ++i) {
        uint64_t p = facs[i];
        uint64_t prod = 1 % u;
        for (size_t j = 0; j < pcnt && plist[j] < p; ++j)
            prod = mulmodA373361(prod, plist[j] % u, u);
        uint64_t term = mulmodA373361(prod, exps[i] % u, u);
        total = (total + term) % u;
    }
    free(plist);

    return (seq_t)gcdA373361_u64(u, total);
}
