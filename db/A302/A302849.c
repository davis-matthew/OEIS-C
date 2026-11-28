/*
 * A302849  Permutation of natural numbers: a(1) = 1, a(2) = 2; for n > 2,
 *          a(n) = A064989(4+A003961(n-2)).
 * https://oeis.org/A302849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(2)=2; for n>2, a(n) = A064989(4 + A003961(n-2))
 * Range:     u8 n <= 49, u16 n <= 1537, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   factor_u64, is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime_u64.h"
#include "../utils/next_prime.h"

static uint64_t A003961_val(uint64_t m)
{
    uint64_t result = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= q;
            }
        }
    }
    if (m > 1) result *= next_prime(m);
    return result;
}

static uint64_t A064989_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (!is_prime_u64(p)) --p;
    return p;
}

static seq_t A064989_val(uint64_t m)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    factor_u64(m, pr, ex, &cnt);
    seq_t result = 1;
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        seq_t base = (seq_t)A064989_prev_prime(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) result *= base;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 1;
    if (n == 2) return 2;
    uint64_t m = A003961_val((uint64_t)(n - 2)) + 4;
    return A064989_val(m);
}
