/*
 * A291759  Binary encoding of 2-digits in ternary representation of
 *          A048673(n).
 * https://oeis.org/A291759
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A289814(A048673(n)); A048673(n) = (A003961(n)+1)/2;
 *            A289814(m) = binary number whose i-th bit is 1 iff the i-th
 *            ternary digit of m is 2
 * Range:     u8 n <= 47, u16 n <= 1535, u32 n <= 16384, u64 n <= 16384,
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

static seq_t A289814_a(seq_t m)
{
    seq_t res = 0;
    unsigned pos = 0;
    while (m > 0) {
        if (m % 3 == 2)
            res |= ((seq_t)1 << pos);
        m /= 3;
        pos++;
    }
    return res;
}

seq_t a(idx_t n)
{
    return A289814_a(A048673_a(n));
}
