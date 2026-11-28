/*
 * A340191  Difference between A063994 and its Möbius transform.
 * https://oeis.org/A340191
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = -Sum_{d|n, d<n} mu(n/d) * A063994(d), A063994(m) =
 *            Product_{p|m} gcd(p-1, m-1)
 * Range:     i8 n <= 261, i16 n <= 8191, i32 n <= 8191, i64 n <= 8191,
 *            i128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static uint64_t A340191_gcd(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static seq_t A063994_a(uint64_t n)
{
    if (n == 1) return (seq_t)1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(n, primes, exps, &cnt);
    seq_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t g = A340191_gcd(primes[i] - 1, n - 1);
        prod *= (seq_t)g;
    }
    return prod;
}

static int A340191_mu(uint64_t m)
{
    if (m == 1) return 1;
    int k = 0;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            ++k;
        }
    }
    if (m > 1) ++k;
    return (k & 1) ? -1 : 1;
}

static seq_t A340191_term(uint64_t d, uint64_t n)
{
    /* d < n divisor */
    int mu = A340191_mu(n / d);
    if (mu == 0) return (seq_t)0;
    seq_t v = A063994_a(d);
    return (mu > 0) ? v : -v;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    seq_t sum = 0;
    for (uint64_t d = 1; d <= n / d; ++d) {
        if (n % d == 0) {
            uint64_t d2 = n / d;
            if (d < n) sum += A340191_term(d, n);
            if (d2 != d && d2 < n) sum += A340191_term(d2, n);
        }
    }
    return -sum;
}
