/*
 * A353638  a(n) = 1 if n is odd and A064989(sigma(n)) < A064989(n), otherwise
 *          0. Here A064989 shifts the prime factorization one step towards
 *          lower primes, and sigma is the sum of divisors function.
 * https://oeis.org/A353638
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n odd and A064989(sigma(n)) < A064989(n), else 0
 * Range:     u8 n <= 262, u16 n <= 62000, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A353638_prev_prime(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 1 && !is_prime((idx_t)q)) --q;
    return q;
}

static seq_t A353638_shift(uint64_t x)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    seq_t result = 1;
    if (x <= 1) return result;
    factor_u64(x, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        seq_t base = (seq_t)A353638_prev_prime(pr[i]);
        for (uint64_t k = 0; k < ex[i]; ++k) result *= base;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n < 1 || (n & 1u) == 0) return 0;

    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    uint64_t sg = 1;
    factor_u64((uint64_t)n, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t term = 1, pw = 1;
        for (uint64_t k = 0; k < ex[i]; ++k) {
            pw *= pr[i];
            term += pw;
        }
        sg *= term;
    }

    seq_t sn = A353638_shift((uint64_t)n);
    seq_t ss = A353638_shift(sg);
    return (ss < sn) ? (seq_t)1 : (seq_t)0;
}
