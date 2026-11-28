/*
 * A294903  Number of divisors of n that are in A257691.
 * https://oeis.org/A294903
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{d|n} A294905(d), where A294905(d) = 1 if the sum of
 *            binary popcounts of the proper divisors of d is <= popcount(d),
 *            else 0 (direct divisor enumeration)
 * Range:     u8 n <= 25000, u16 n <= 25000, u32 n <= 25000, u64 n <= 25000,
 *            u128 n <= 25000, big any n
 * Validated: full, pass, 25000 terms through n = 25000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A294903_ok(idx_t d)
{
    idx_t sum = 0;
    for (idx_t i = 1; i <= d / i; ++i) {
        if (d % i == 0) {
            if (i < d)
                sum += (idx_t)__builtin_popcountll((unsigned long long)i);
            idx_t j = d / i;
            if (j != i && j < d)
                sum += (idx_t)__builtin_popcountll((unsigned long long)j);
        }
    }
    return sum <= (idx_t)__builtin_popcountll((unsigned long long)d);
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    idx_t cnt = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            cnt += (idx_t)A294903_ok(i);
            idx_t j = n / i;
            if (j != i)
                cnt += (idx_t)A294903_ok(j);
        }
    }
    return (seq_t)cnt;
}
