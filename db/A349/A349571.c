/*
 * A349571  Dirichlet convolution of A048673 with A055615 (Dirichlet inverse
 *          of n).
 * https://oeis.org/A349571
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} A048673(n/d) * A055615(d), where A055615(d) =
 *            d*mu(d) and A048673(m) = (A003961(m)+1)/2. Only squarefree d
 *            contribute, so the code sums over subsets of the distinct primes
 *            of n
 * Range:     i8 n <= 23, i16 n <= 767, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t pr[64];
    uint64_t ex[64];
    uint64_t q[64];
    size_t k = 0;
    factor_u64((uint64_t)n, pr, ex, &k);

    seq_t base = 1;
    for (size_t i = 0; i < k; ++i) {
        q[i] = next_prime(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e)
            base *= (seq_t)q[i];
    }

    seq_t sum = 0;
    uint64_t total = (uint64_t)1 << k;
    for (uint64_t mask = 0; mask < total; ++mask) {
        seq_t Q = 1;
        seq_t d = 1;
        int bits = 0;
        for (size_t i = 0; i < k; ++i) {
            if (mask & ((uint64_t)1 << i)) {
                Q *= (seq_t)q[i];
                d *= (seq_t)pr[i];
                ++bits;
            }
        }
        seq_t sub = base / Q;
        seq_t a048 = (sub + 1) / 2;
        seq_t term = a048 * d;
        if (bits & 1) sum -= term;
        else sum += term;
    }
    return sum;
}
