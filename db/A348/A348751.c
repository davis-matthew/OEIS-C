/*
 * A348751  Numbers k for which A348750(k) < k.
 * https://oeis.org/A348751
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A348750(k) < k, where A348750(k) =
 *            A064989(A064989(sigma(A003961(A003961(k))))); computed by a
 *            incremental search over k, with found terms cached
 * Range:     u8 n <= 51, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   factor_u64, is_prime, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"
#include "../utils/next_prime.h"

static idx_t A348750_prev_prime(idx_t n)
{
    idx_t p = n - 1;
    for (;; --p)
    {
        if (is_prime(p)) return p;
    }
}

static uint64_t A348750_shift_down_once(uint64_t m)
{
    uint64_t primes[32], exps[32];
    size_t count;
    factor_u64(m, primes, exps, &count);
    uint64_t res = 1;
    for (size_t i = 0; i < count; ++i) {
        uint64_t prime = primes[i];
        if (prime == 2)
            continue;
        uint64_t prev = A348750_prev_prime(prime);
        unsigned int exp = (unsigned int)exps[i];
        for (unsigned int k = 0; k < exp; ++k)
            res *= prev;
    }
    return res;
}

static seq_t A348750_a(idx_t n)
{
    if (n == 0)
        return 0;
    uint64_t primes_n[32], exps_n[32];
    size_t cnt_n;
    factor_u64((uint64_t)n, primes_n, exps_n, &cnt_n);
    seq_t result = 1;
    for (size_t i = 0; i < cnt_n; ++i) {
        uint64_t p   = primes_n[i];
        unsigned int e = (unsigned int)exps_n[i];
        uint64_t q1 = next_prime(p);
        uint64_t q  = next_prime(q1);
        __int128 pw = 1;
        for (unsigned int j = 0; j < e + 1; ++j)
            pw *= q;
        uint64_t val = (uint64_t)((pw - 1) / (q - 1));
        uint64_t t1 = A348750_shift_down_once(val);
        uint64_t t2 = A348750_shift_down_once(t1);
        result *= (seq_t)t2;
    }
    return result;
}

static uint64_t *A348751_terms = NULL;
static size_t A348751_count = 0;
static size_t A348751_cap = 0;
static uint64_t A348751_next_k = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A348751_count < (size_t)n) {
        uint64_t k = A348751_next_k++;
        if (A348750_a((idx_t)k) < (seq_t)k) {
            if (A348751_count == A348751_cap) {
                size_t nc = A348751_cap ? A348751_cap * 2 : 128;
                A348751_terms = (uint64_t *)realloc(A348751_terms, nc * sizeof(uint64_t));
                A348751_cap = nc;
            }
            A348751_terms[A348751_count++] = k;
        }
    }
    return (seq_t)A348751_terms[n - 1];
}
