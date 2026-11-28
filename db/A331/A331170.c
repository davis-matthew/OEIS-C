/*
 * A331170  a(n) = min(n, A122111(n)), where A122111 conjugates the prime
 *          factorization of n.
 * https://oeis.org/A331170
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min(n, A122111(n)); A122111 conjugates the partition of
 *            prime indices of n, computed with values capped at n
 * Range:     u8 n <= 256, u16 n <= 65536, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, nth_prime, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi.h"
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    if (n <= 2) return (seq_t)n;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t pcnt = 0;
    factor_u64((uint64_t)n, primes, exps, &pcnt);

    uint64_t indices[128];
    size_t cnt = 0;
    for (size_t i = 0; i < pcnt; ++i) {
        uint64_t idx = (uint64_t)prime_pi((idx_t)primes[i]);
        for (uint64_t e = 0; e < exps[i]; ++e)
            indices[cnt++] = idx;
    }

    /* insertion sort */
    for (size_t i = 1; i < cnt; ++i) {
        uint64_t v = indices[i];
        size_t j = i;
        while (j > 0 && indices[j - 1] > v) {
            indices[j] = indices[j - 1];
            --j;
        }
        indices[j] = v;
    }

    uint64_t result = 1;
    uint64_t remaining = cnt;
    uint64_t last_part = 1;
    size_t pos = 0;
    uint64_t lim = (uint64_t)n;
    while (pos < cnt) {
        uint64_t current = indices[pos];
        size_t freq = 0;
        while (pos < cnt && indices[pos] == current) {
            ++freq;
            ++pos;
        }
        uint64_t length = current - last_part + 1;
        uint64_t p = nth_prime((idx_t)remaining);
        for (uint64_t k = 0; k < length; ++k) {
            if (result > lim / p) return (seq_t)n;
            result *= p;
        }
        remaining -= freq;
        last_part = current + 1;
    }
    return (seq_t)(result < lim ? result : lim);
}
