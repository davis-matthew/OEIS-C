/*
 * A373362  a(n) = gcd(A001414(n), A276085(n)), where A001414 is the sum of
 *          prime factors with repetition, and A276085 is the primorial base
 *          log-function.
 * https://oeis.org/A373362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A001414(n), A276085(n))
 * Range:     u8 n <= 262, u16 n <= 55828, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-22)
 * Helpers:   build_primes_upto, factor_u64, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/gcd.h"

/* helper: multiply a by b modulo mod, all in seq_t */
static inline seq_t mod_mul_seq_t(seq_t a, seq_t b, seq_t mod)
{
    return (a * b) % mod;
}

/* static cache for primes up to the maximum n (10000) */
static uint64_t *primes = NULL;
static size_t   primes_cnt = 0;
static int      primes_inited = 0;

/* Computes sum of prime factors (with multiplicity) in seq_t */
static seq_t sum_prime_factors(uint64_t n)
{
    seq_t sum = 0;
    uint64_t p[64], e[64];
    size_t pcnt = 0;
    factor_u64(n, p, e, &pcnt);
    for (size_t i = 0; i < pcnt; ++i) {
        sum += (seq_t)p[i] * (seq_t)e[i];
    }
    return sum;
}

/* Computes A276085(n) modulo mod = sum of prime factors */
static seq_t primorial_weight_mod(seq_t mod, uint64_t p)
{
    seq_t prod = 1;
    for (size_t j = 0; j < primes_cnt; ++j) {
        if (primes[j] >= p) break;
        prod = mod_mul_seq_t(prod, (seq_t)primes[j], mod);
    }
    return prod;
}

seq_t a(idx_t n)
{
    if (n == 1) return 0;            /* a(1) = 0 */

    seq_t sum = sum_prime_factors((uint64_t)n);   /* A001414(n) */

    uint64_t p[64], e[64];
    size_t pcnt = 0;
    factor_u64((uint64_t)n, p, e, &pcnt);

    /* the primorial weights need every prime below the largest factor; the
       list grows to cover it (the old fixed list stopped at 10000, wrong
       from n = 30111 = 3*10037) */
    {
        static uint64_t limit = 0;
        uint64_t pmax = 0;
        for (size_t i = 0; i < pcnt; ++i) if (p[i] > pmax) pmax = p[i];
        if (!primes_inited || pmax > limit) {
            if (primes) free(primes);
            primes = NULL;
            limit = pmax < 10000 ? 10000 : 2 * pmax;
            build_primes_upto((idx_t)limit, &primes, &primes_cnt);
            primes_inited = 1;
        }
    }

    seq_t tmod = 0;                 /* A276085(n) modulo sum */
    for (size_t i = 0; i < pcnt; ++i) {
        seq_t prim = primorial_weight_mod(sum, p[i]);   /* previous-primorial mod */
        seq_t add = mod_mul_seq_t(prim, (seq_t)e[i], sum);
        tmod = (tmod + add) % sum;
    }

    return gcd(sum, tmod);          /* A373362(n) */
}
