/*
 * A326057  a(n) = gcd(A003961(n)-2n, A003961(n)-sigma(n)), where A003961(n)
 *          is fully multiplicative function with a(prime(k)) = prime(k+1).
 * https://oeis.org/A326057
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd( A003961(n)-2n , A003961(n)-sigma(n) )
 * Range:     u8 n <= 53, u16 n <= 1535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-24)
 * Helpers:   build_primes_upto, factor_u64, gcd, ipow_u64_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* A003961(n) is the fully multiplicative function with a(prime(k)) = prime(k+1) */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

#include <string.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/gcd.h"
#include "../utils/ipow_u64_idx.h"

/* Helper: safe multiplication for seq_t */
static inline seq_t seq_mul(seq_t a, seq_t b) {
    return a * b;
}

/* Compute σ(i) by trial division up to √i. */
static seq_t sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

static uint64_t *prime_list       = NULL;   /* list of primes up to current limit */
static size_t   prime_list_cnt    = 0;      /* number of primes in prime_list     */
static uint32_t *prime_index      = NULL;   /* prime_index[p] = position in prime_list (UINT32_MAX if not prime) */
static bool      primes_ready     = false;  /* whether prime data is initialized    */

/* Initialise (or enlarge) the prime tables up to a limit that guarantees
   that for all primes ≤ n, the next prime is also in the list. */
static void init_primes(idx_t n)
{
    idx_t limit = n * 2 + 100;   /* By Bertrand, next prime after p ≤ 2p ≤ 2n */
    if (limit < 10) limit = 10;

    /* If already built for a larger limit, keep it */
    if (primes_ready) {
        if (prime_list_cnt > 0 && prime_list_cnt > 0 && prime_list[prime_list_cnt - 1] >= limit)
            return;
    }

    /* free the old tables and go to at least twice the old limit (the old
       code rebuilt for nearly every n and leaked both: SIGSEGV at 20812) */
    {
        static idx_t built = 0;
        if (limit < 2 * built) limit = 2 * built;
        built = limit;
    }
    free(prime_list);
    free(prime_index);
    prime_list = NULL;
    prime_list_cnt = 0;
    /* Build primes */
    build_primes_upto(limit, &prime_list, &prime_list_cnt);

    /* Build index map for quick lookup of prime positions */
    prime_index = (uint32_t *)malloc((size_t)(limit + 2) * sizeof(uint32_t));
    for (size_t i = 0; i <= (size_t)(limit + 1); ++i)
        prime_index[i] = UINT32_MAX;  /* sentinel for "not a prime" */

    for (size_t i = 0; i < prime_list_cnt; ++i)
        prime_index[(size_t)prime_list[i]] = (uint32_t)i;

    primes_ready = true;
}

/* Main sequence function, valid for any n ≥ 1. */
seq_t a(idx_t n)
{
    /* Initialise prime tables (ensure they are large enough for n). */
    if (!primes_ready || (prime_list && prime_list[prime_list_cnt - 1] < n * 2 + 100))
        init_primes(n);

    /* Compute sigma(n). */
    seq_t sigma = sigma_of(n);

    /* Compute 2*n as seq_t. */
    seq_t two_n = (seq_t)n * (seq_t)2;

    /* Factor n. */
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    /* Compute B(n) = A003961(n) = product next_prime(p)^e */
    seq_t B = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t p  = pr[i];
        uint32_t idx = prime_index[(size_t)p];
        uint64_t next_p = prime_list[(size_t)(idx + 1)];   /* next prime in the list */

        seq_t pow = ipow_u64_idx(next_p, (idx_t)ex[i]);
        B = seq_mul(B, pow);
    }

    /* Absolute differences: |B - 2n| and |B - sigma(n)| */
    seq_t diff1 = (B > two_n) ? (B - two_n) : (two_n - B);
    seq_t diff2 = (B > sigma)  ? (B - sigma ) : (sigma   - B);

    /* Return gcd of the two differences */
    return gcd(diff1, diff2);
}
