/*
 * A351604  a(n) = n^6 * Sum_{d^2|n} 1 / d^6.
 * https://oeis.org/A351604
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = n^6 * Sum_{d^2|n} 1 / d^6 (multiplicative) a(p^e) = p^6 *
 *            (p^(6*e) - p^(6*floor((e-1)/2))) / (p^6 - 1) Implementation uses
 *            prime factorisation and 128‑bit temporaries to avoid overflow
 *            for 64‑bit builds
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 40, u64 n <= 1623,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

/* power of an unsigned 64‑bit integer base raised to an
   integer exponent, computed in 128‑bit to avoid overflow. */
static seq_t pow_u64_seq(uint64_t base, int exp)
{
    seq_t r = 1;
    int i;
    for (i = 0; i < exp; ++i) r *= (seq_t)base;
    return r;
}

static seq_t pow_u64(uint64_t base, int exp)
{
    unsigned __int128 res = 1;
    for (int i = 0; i < exp; ++i)
        res *= (unsigned __int128)base;
    return (seq_t)res;
}

/* a(p^e) = sum over d^2 | p^e of (p^e / d)^6 = sum_{j=0..e/2} p^(6(e-j)), in
   seq_t: no division, so it is exact under big and right mod 2^w at a fixed
   width (the old closed form multiplied p^6 (p^(6e) - p^(6k)) in 128 bits,
   which overflows from p = 1627) */
static seq_t a_prime_power(uint64_t p, int e)
{
    seq_t s = 0;
    int j;
    for (j = 0; 2 * j <= e; ++j)
        s += pow_u64_seq(p, 6 * (e - j));
    return s;
}

/* Public sequence function */
seq_t a(idx_t n)
{
    if (n == 0)    /* safety guard – OEIS offset starts at 1 */
        return 0;

    /* prime factorisation */
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(n, primes, exps, &cnt);

    seq_t result = 1;
    for (size_t i = 0; i < cnt; ++i)
        result *= a_prime_power(primes[i], (int)exps[i]);

    return result;
}
