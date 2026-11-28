/*
 * A354198  a(n) = A064989(A064989(sigma(sigma(sigma(A003961(A003961(n))))))),
 *          where A003961 shifts the prime factorization of n one step towards
 *          larger primes, and A064989 shifts it back towards smaller primes.
 * https://oeis.org/A354198
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) =
 *            A064989(A064989(sigma(sigma(sigma(A003961(A003961(n)))))))
 * Range:     u8 n <= 26, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   factor_u64, is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime_u64.h"
#include "../utils/next_prime.h"

static uint64_t A354198_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (!is_prime_u64(p)) --p;
    return p;
}

static uint64_t A354198_pow(uint64_t b, uint64_t e)
{
    uint64_t r = 1;
    while (e) {
        if (e & 1) r *= b;
        b *= b;
        e >>= 1;
    }
    return r;
}

/* A003961 */
static uint64_t A354198_up(uint64_t n)
{
    if (n <= 1) return 1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(n, pr, ex, &cnt);
    uint64_t r = 1;
    for (size_t i = 0; i < cnt; ++i)
        r *= A354198_pow(next_prime(pr[i]), ex[i]);
    return r;
}

/* A064989 */
static uint64_t A354198_down(uint64_t n)
{
    if (n <= 1) return 1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(n, pr, ex, &cnt);
    uint64_t r = 1;
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        r *= A354198_pow(A354198_prev_prime(pr[i]), ex[i]);
    }
    return r;
}

static uint64_t A354198_sigma(uint64_t n)
{
    if (n <= 1) return 1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(n, pr, ex, &cnt);
    uint64_t r = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t term = 1, pw = 1;
        for (uint64_t k = 0; k < ex[i]; ++k) {
            pw *= pr[i];
            term += pw;
        }
        r *= term;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    x = A354198_up(x);
    x = A354198_up(x);
    x = A354198_sigma(x);
    x = A354198_sigma(x);
    x = A354198_sigma(x);
    x = A354198_down(x);
    x = A354198_down(x);
    return (seq_t)x;
}
