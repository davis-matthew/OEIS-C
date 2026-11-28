/*
 * A346087  a(n) = min(A071178(n), A329348(n)).
 * https://oeis.org/A346087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min(A071178(n), A329348(n)); A071178 = exponent of the
 *            greatest prime factor of n, A329348 = least significant nonzero
 *            digit of the primorial-base expansion of A108951(n). Since
 *            A329348(n) >= 1, a(n) = A071178(n) whenever that is <= 1
 * Range:     u8 n <= 108, u16 n <= 108, u32 n <= 108, u64 n <= 108,
 *            u128 n <= 108, big any n
 * Validated: partial, pass, 108 terms through n = 108 (2026-11-21)
 * Helpers:   build_primes_upto, factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"

static uint64_t A071178_exp_value(uint64_t n)
{
    if (n <= 1)
        return 0;

    uint64_t temp = n;
    uint64_t largest = 0;
    uint64_t ex = 0;

    if (temp % 2 == 0) {
        uint64_t cnt = 0;
        while (temp % 2 == 0) {
            temp /= 2;
            cnt++;
        }
        largest = 2;
        ex = cnt;
    }

    for (uint64_t f = 3; f <= temp / f; f += 2) {
        if (temp % f == 0) {
            uint64_t cnt = 0;
            while (temp % f == 0) {
                temp /= f;
                cnt++;
            }
            if (f > largest) {
                largest = f;
                ex = cnt;
            }
        }
    }

    if (temp > 1) {
        if (temp > largest) {
            largest = temp;
            ex = 1;
        }
    }

    return ex;
}

static uint64_t *A329348_primes = NULL;
static size_t     A329348_prime_cnt = 0;
static uint64_t   A329348_limit = 0;

static void A329348_init_primes(uint64_t n)
{
    if (A329348_primes != NULL && A329348_limit >= 2 * n + 100) return;
    uint64_t limit = A329348_limit ? A329348_limit : 20000;
    while (limit < 2 * n + 100) limit *= 2;
    free(A329348_primes);
    A329348_primes = NULL;
    build_primes_upto(limit, &A329348_primes, &A329348_prime_cnt);
    if (!A329348_primes) abort();
    A329348_limit = limit;
}

static int A329348_prime_index(uint64_t p)
{
    size_t lo = 0, hi = A329348_prime_cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A329348_primes[mid] < p) lo = mid + 1; else hi = mid;
    }
    return (int)lo;
}

static uint64_t A329348_mod_pow(uint64_t base, uint64_t e, uint64_t mod)
{
    uint64_t res = 1 % mod;
    base %= mod;
    while (e > 0) {
        if (e & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        e >>= 1;
    }
    return res;
}

static uint64_t A329348_mod_inv(uint64_t a, uint64_t mod)
{
    return A329348_mod_pow(a, mod - 2, mod);
}

static uint64_t A329348_value(uint64_t n)
{
    if (n == 1) return 1;

    A329348_init_primes(n);

    uint64_t pf[16], ex[16];
    size_t cnt = 0;
    factor_u64(n, pf, ex, &cnt);

    for (size_t k = 1; k <= A329348_prime_cnt; ++k) {
        uint64_t pkprime = A329348_primes[k];
        uint64_t pkmod = 1 % pkprime;
        for (size_t i = 0; i <= k - 1; ++i) {
            pkmod = (pkmod * A329348_primes[i]) % pkprime;
        }
        uint64_t inv_pkmod = A329348_mod_inv(pkmod, pkprime);

        uint64_t m_mod = 1 % pkprime;
        for (size_t i = 0; i < cnt; ++i) {
            int idx = A329348_prime_index(pf[i]);
            uint64_t prim_mod = 1 % pkprime;
            for (int j = 0; j <= idx; ++j) {
                prim_mod = (prim_mod * A329348_primes[j]) % pkprime;
            }
            m_mod = (m_mod * A329348_mod_pow(prim_mod, ex[i], pkprime)) % pkprime;
        }

        uint64_t digit = (m_mod * inv_pkmod) % pkprime;
        if (digit != 0) return digit;
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t e = A071178_exp_value((uint64_t)n);
    if (e <= 1) return (seq_t)e;
    uint64_t d = A329348_value((uint64_t)n);
    return (seq_t)(e < d ? e : d);
}
