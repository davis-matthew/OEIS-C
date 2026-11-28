/*
 * A182291  Duplicate of A071294.
 * https://oeis.org/A182291
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = number of bases b in 1..2n for which 2n+1 is a strong
 *            pseudoprime (duplicate of A071294): 2n if 2n+1 is prime, else (1
 *            + Sum_{j=0..k1-1} 2^(j*k)) * Prod_{p|2n+1} gcd(q, odd part of
 *            p-1)
 * Range:     i8 n <= 54, i16 n <= 54, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   factor_u64, gcd, is_prime_seq, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/gcd.h"
#include "../utils/is_prime_seq.h"
#include "../utils/pow2.h"

static seq_t A071294_a(idx_t n)
{
    seq_t N = (seq_t)n * 2 + 1;

    if (is_prime_seq(N))
        return N - 1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt;
    factor_u64((uint64_t)N, primes, exps, &cnt);

    size_t omega_n = cnt;

    size_t min_v2 = (size_t)-1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t pm1 = primes[i] - 1;
        size_t v2 = 0;
        while ((pm1 & 1ULL) == 0) { ++v2; pm1 >>= 1; }
        if (v2 < min_v2) min_v2 = v2;
    }

    uint64_t qodd = (uint64_t)N - 1;
    while ((qodd & 1ULL) == 0) qodd >>= 1;
    seq_t q = qodd;

    seq_t sum = 1;
    for (size_t j = 0; j < min_v2; ++j) {
        seq_t term = pow2((idx_t)(j * omega_n));
        sum += term;
    }

    seq_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t pm1 = primes[i] - 1;
        while ((pm1 & 1ULL) == 0) pm1 >>= 1;
        seq_t qi = pm1;
        prod *= gcd(q, qi);
    }

    return sum * prod;
}

seq_t a(idx_t n)
{
    return A071294_a(n);
}
