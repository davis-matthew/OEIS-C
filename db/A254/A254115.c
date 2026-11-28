/*
 * A254115  Permutation of natural numbers: a(n) = A254104(A048673(n)).
 * https://oeis.org/A254115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A254104(A048673(n)), where A048673(n) = (A003961(n)+1)/2
 *            and A254104(0)=0, A254104(3k)=1+2*A254104(2k-1),
 *            A254104(3k+1)=1+2*A254104(2k), A254104(3k+2)=2*A254104(k+1)
 * Range:     u8 n <= 47, u16 n <= 1376, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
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

static seq_t A254115_A048673(idx_t n)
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

/* Each step gives value = 2*t + b with b in {0,1}; recursion is a single chain. */
static seq_t A254115_A254104(seq_t m)
{
    if (m == (seq_t)0)
        return (seq_t)0;
    seq_t k = m / 3;
    int r = (int)(m % 3);
    if (r == 0) {
        seq_t t = A254115_A254104(k + k - (seq_t)1);
        return t + t + (seq_t)1;
    } else if (r == 1) {
        seq_t t = A254115_A254104(k + k);
        return t + t + (seq_t)1;
    } else {
        seq_t t = A254115_A254104(k + (seq_t)1);
        return t + t;
    }
}

seq_t a(idx_t n)
{
    return A254115_A254104(A254115_A048673(n));
}
