/*
 * A099849  Partial sums of A008480.
 * https://oeis.org/A099849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1) = A008480(1) = 1, a(n) = a(n-1) + A008480(n), where
 *            A008480(n) = (sum k_j)! / prod(k_j!) for n = prod p_j^k_j
 * Range:     u8 n <= 97, u16 n <= 5199, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   binomial, factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/factor_u64.h"

static seq_t A008480_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t   cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);

    idx_t sum = 0;
    seq_t res = (seq_t)1;

    for (size_t i = 0; i < cnt; ++i) {
        idx_t k = (idx_t)exps[i];
        sum += k;
        seq_t choose = binomial(sum, k);
        res *= choose;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t total = (seq_t)0;
    for (idx_t i = 1; i <= n; ++i)
        total += A008480_a(i);
    return total;
}
