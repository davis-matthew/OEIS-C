/*
 * A380531  a(n) is the multiplicative order of -4 modulo prime(n); a(1) = 0
 *          for completion.
 * https://oeis.org/A380531
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) is the multiplicative order of -4 modulo the n-th prime;
 *            a(1)=0
 * Range:     u8 n <= 54, u16 n <= 6542, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   build_primes_upto, powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/build_primes_upto.h"
#include "../utils/powmod.h"

/* Return (-4) modulo p, i.e. p-4 if p>4, otherwise p-4+ p */
static seq_t mod_minus_four(uint64_t p)
{
    long long val = (long long)p - 4;
    if (val < 0) val += p;          /* handles p == 3 */
    return (seq_t)val;
}

static uint64_t *prime_tbl = NULL;      /* array of primes */
static size_t prime_cnt  = 0;           /* number of primes stored */

/* Make sure we have at least n primes precomputed */
static void ensure_primes(idx_t n)
{
    if (prime_cnt >= (size_t)n) return;

    /* Estimate an upper bound for the n-th prime */
    idx_t limit;
    if (n < 6) {
        limit = 15;
    } else {
        double dn   = (double)n;
        double lim  = dn * (log(dn) + log(log(dn))) + 3.0; /* proven upper bound for n ≥ 6 */
        limit = (idx_t)lim;
    }

    build_primes_upto(limit, &prime_tbl, &prime_cnt);
}

/* Multiplicative order of -4 modulo p (p odd prime) */
static seq_t order_of_minus_four(uint64_t p)
{
    if (p == 2) return 0; /* not used, but keep for safety */

    /* factor p-1 completely first, then divide the order by each of its
       primes while -4 stays a root of 1 (the old loop stopped at q^2 > the
       already reduced order and missed large prime factors of p-1:
       a(124) = 22, not 682) */
    seq_t base = mod_minus_four(p);
    uint64_t r = p - 1, m = p - 1, q, qs[64];
    int nq = 0, i;
    for (q = 2; q * q <= m; q++)
        if (m % q == 0) { qs[nq++] = q; while (m % q == 0) m /= q; }
    if (m > 1) qs[nq++] = m;
    for (i = 0; i < nq; i++)
        while (r % qs[i] == 0 && powmod(base, r / qs[i], (seq_t)p) == (seq_t)1)
            r /= qs[i];
    return (seq_t)r;
}

/* Main sequence function requested by the problem specification. */
seq_t a(idx_t n)
{
    if (n == 1) return 0;          /* completion value for the first index */

    ensure_primes(n);
    if (n > prime_cnt) return 0;   /* fallback, should not happen for n ≤ 10000 */

    uint64_t p = prime_tbl[n - 1];  /* nth prime */
    return order_of_minus_four(p);
}
