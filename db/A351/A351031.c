/*
 * A351031  a(n) = Product_{d|n, d<n} A019565(A304759(d)).
 * https://oeis.org/A351031
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{d|n, d<n} A019565(A304759(d)), with A304759(d) =
 *            A289813(A048673(d)), A048673(m) = (A003961(m)+1)/2
 * Range:     u8 n <= 23, u16 n <= 47, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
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

static seq_t A048673_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;

    factor_u64((uint64_t)n, primes, exps, &cnt);

    seq_t prod = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]);
        for (uint64_t k = 0; k < exps[i]; ++k)
            prod = prod * (seq_t)np;
    }
    return (prod + (seq_t)1) / (seq_t)2;
}

static seq_t A289813_recur(seq_t x)
{
    if (x == 0)
        return 0;
    seq_t r = A289813_recur(x / 3);
    if (x % 3 == 1)
        return (r << 1) | 1;
    return r << 1;
}

static seq_t A304759_a(idx_t n)
{
    return A289813_recur(A048673_a(n));
}

static seq_t A019565_a(seq_t m)
{
    seq_t result = 1;
    uint64_t p = 2;
    while (m != 0) {
        if ((m & 1) != 0)
            result *= (seq_t)p;
        m >>= 1;
        p = next_prime(p);
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t prod = 1;
    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i != 0)
            continue;
        idx_t j = n / i;
        if (i < n)
            prod *= A019565_a(A304759_a(i));
        if (j != i && j < n)
            prod *= A019565_a(A304759_a(j));
    }
    return prod;
}
