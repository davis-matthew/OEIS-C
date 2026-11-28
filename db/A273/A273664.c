/*
 * A273664  a(n) = A249746(A032766(n)).
 * https://oeis.org/A273664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A249746(floor(3*n/2)); A249746(k) = 1 + f(A003961(2k-1)),
 *            f(m) = 2*floor(m/6) + ((m mod 6)-1)/4
 * Range:     u8 n <= 41, u16 n <= 4001, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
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

static seq_t A273664_pow(seq_t base, unsigned int e)
{
    seq_t result = 1;
    while (e) {
        if (e & 1U)
            result *= base;
        e >>= 1U;
        if (e)
            base *= base;
    }
    return result;
}

static seq_t A273664_A249746(uint64_t k)
{
    if (k == 0)
        return 0;

    uint64_t t = 2 * k - 1;

    uint64_t primes[64], exps[64];
    size_t cnt = 0;
    factor_u64(t, primes, exps, &cnt);

    seq_t m = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t pn = next_prime(primes[i]);
        m *= A273664_pow((seq_t)pn, (unsigned int)exps[i]);
    }

    seq_t q = m / 6;
    seq_t r = m % 6;
    seq_t res = (seq_t)2 * q + 1;
    if (r == 5)
        res += 1;
    return res;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)((unsigned __int128)n * 3u / 2u);
    return A273664_A249746(k);
}
