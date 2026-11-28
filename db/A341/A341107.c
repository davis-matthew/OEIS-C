/*
 * A341107  a(n) = A341108(n)/A195441(n).
 * https://oeis.org/A341107
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A341108(n)/A195441(n), where A341108(n) =
 *            A163176(n+1)*A003557(n+1) and A195441(n) = product of primes p
 *            <= (n+2)/(2+(n mod 2)) for which the digit sum of n+1 in base p
 *            is >= p
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 19, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static size_t A163176_prime_count = 0;
static uint32_t *A163176_primes = NULL;
static bool *A163176_prime_mark = NULL;
static idx_t A163176_max_primes = 0;

static void A163176_ensure_primes(idx_t limit)
{
    if (limit <= A163176_max_primes)
        return;

    free(A163176_prime_mark);
    free(A163176_primes);
    A163176_prime_mark = NULL;
    A163176_primes = NULL;
    A163176_prime_count = 0;

    A163176_max_primes = limit;

    A163176_prime_mark = (bool *)malloc(sizeof(bool) * (A163176_max_primes + 1));
    if (!A163176_prime_mark)
        abort();

    for (idx_t i = 0; i <= A163176_max_primes; ++i)
        A163176_prime_mark[i] = true;
    A163176_prime_mark[0] = false;
    if (A163176_max_primes >= 1) A163176_prime_mark[1] = false;

    for (idx_t i = 2; i * i <= A163176_max_primes; ++i) {
        if (!A163176_prime_mark[i])
            continue;
        for (idx_t j = i * i; j <= A163176_max_primes; j += i)
            A163176_prime_mark[j] = false;
    }

    A163176_prime_count = 0;
    for (idx_t i = 2; i <= A163176_max_primes; ++i)
        if (A163176_prime_mark[i])
            ++A163176_prime_count;

    A163176_primes = (uint32_t *)malloc(sizeof(uint32_t) * (A163176_prime_count + 1));
    if (!A163176_primes)
        abort();

    size_t k = 0;
    for (idx_t i = 2; i <= A163176_max_primes; ++i)
        if (A163176_prime_mark[i])
            A163176_primes[k++] = (uint32_t)i;
}

static seq_t A163176_pow_seq(seq_t base, idx_t exp)
{
    seq_t res = (seq_t)1;
    while (exp) {
        if (exp & 1)
            res *= base;
        exp >>= 1;
        if (exp)
            base *= base;
    }
    return res;
}

static seq_t A163176_a(idx_t n)
{
    if (n < 1)
        return (seq_t)1;

    A163176_ensure_primes(n);

    seq_t result = (seq_t)1;

    for (size_t idx = 0; idx < A163176_prime_count; ++idx) {
        uint32_t p = A163176_primes[idx];

        idx_t exp_mink = 0;
        idx_t denom = (idx_t)(p - 1);
        while (denom <= n - 1) {
            exp_mink += (n - 1) / denom;
            if (denom > (n - 1) / p)
                break;
            denom *= p;
        }

        idx_t exp_fact = 0;
        idx_t power = p;
        while (power <= n) {
            exp_fact += n / power;
            if (power > n / p)
                break;
            power *= p;
        }

        idx_t exponent = exp_mink - exp_fact;
        if (exponent > 0) {
            result *= A163176_pow_seq((seq_t)p, exponent);
        }
    }

    return result;
}

static seq_t A003557_a(idx_t n)
{
    seq_t result = 1;
    idx_t temp = n;

    for (idx_t p = 2; p <= temp / p; p++) {
        idx_t e = 0;
        while (temp % p == 0) {
            temp /= p;
            e++;
        }
        for (idx_t i = 1; i < e; i++) {
            result *= (seq_t)p;
        }
    }

    return result;
}

static seq_t A341108_a(idx_t n)
{
    return A163176_a(n + 1) * A003557_a(n + 1);
}

static bool A195441_isprime(idx_t x)
{
    if (x < 2) return false;
    for (idx_t d = 2; d <= x / d; d++)
        if (x % d == 0) return false;
    return true;
}

static seq_t A195441_a(idx_t n)
{
    idx_t bound = (n + 2) / (2 + (n & 1));
    idx_t N = n + 1;
    seq_t prod = (seq_t)1;

    for (idx_t p = 2; p <= bound; p++) {
        if (!A195441_isprime(p)) continue;
        idx_t temp = N;
        idx_t sum = 0;
        while (temp != 0) {
            sum += temp % p;
            temp /= p;
        }
        if (sum >= p)
            prod *= (seq_t)p;
    }
    return prod;
}

seq_t a(idx_t n)
{
    return A341108_a(n) / A195441_a(n);
}
