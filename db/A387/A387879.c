/*
 * A387879  Number of prime factors with multiplicity (bigomega) of the least
 *          common multiple of the prime indices of n.
 * https://oeis.org/A387879
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = count of prime factors (with multiplicity) of lcm of the
 *            prime indices of n (OEIS A387879)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-20)
 * Helpers:   build_primes_upto, factor_u64, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/gcd.h"

/* Return the k‑th prime (k ≥ 1).  On first call the prime list
   is built incrementally using trial division.  The list is
   stored in a static array which is expanded as necessary.   */
static uint32_t get_prime(idx_t k)
{
    static uint32_t *pr = NULL;     /* array of primes */
    static size_t sz   = 0;         /* number of primes stored */
    static size_t cap  = 0;         /* allocated capacity */
    static uint32_t cand = 3;       /* candidate after 2 */

    /* initialise the prime table on first use */
    if (sz == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
        sz = 0;
    }

    /* grow the array until we have at least k primes */
    while (sz < (size_t)k) {
        if (sz == 0) {                /* add the first prime */
            pr[sz++] = 2;
            continue;
        }

        /* find the next prime candidate */
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }

        if (!ok) {                    /* not prime – keep searching */
            cand += 2;                /* only odd numbers remain */
            continue;
        }

        /* prime found – store it, grow table if needed */
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }

    return pr[(size_t)k - 1];
}

/* Return A387879(n). */
seq_t a(idx_t n)
{
    if (n < 2)          /* a(1)=0, a(0) undefined but handled as 0 */
        return 0;

    /* Build a list of all primes up to n (inclusive). */
    uint64_t *primes = NULL;
    size_t primecnt = 0;
    build_primes_upto(n, &primes, &primecnt);

    /* Factor n into its distinct prime factors. */
    uint64_t npr[128], nexp[128];
    size_t nfactcnt = 0;
    factor_u64(n, npr, nexp, &nfactcnt);

    /* Map to store the maximum exponent for each prime appearing in the
       factorisation of the lcm of the indices.  Indices are <= n. */
    int maxExp[10001] = {0};   /* 0 .. n inclusive */

    /* For each prime divisor of n, get its index and factorise that index. */
    for (size_t fi = 0; fi < nfactcnt; ++fi) {
        uint64_t p = npr[fi];        /* prime divisor of n */

        /* Find the index of p among the primes array. */
        size_t idx = 1;             /* indices are 1‑based */
        size_t lo = 0, hi = primecnt - 1;
        while (lo <= hi) {
            size_t mid = lo + (hi - lo) / 2;
            if (primes[mid] == p) {
                idx = mid + 1;
                break;
            } else if (primes[mid] < p)
                lo = mid + 1;
            else
                hi = mid - 1;
        }

        /* Factorise the index value idx (it fits in idx_t). */
        uint64_t ip[32], iex[32];
        size_t ic = 0;
        factor_u64(idx, ip, iex, &ic);

        /* Update the maximum exponent for each prime factor of idx. */
        for (size_t ii = 0; ii < ic; ++ii)
            if (iex[ii] > maxExp[ip[ii]])
                maxExp[ip[ii]] = iex[ii];
    }

    /* Sum the stored maximum exponents to get bigomega of the lcm. */
    seq_t sum = 0;
    for (size_t p = 2; p <= n; ++p)
        if (maxExp[p])
            sum += maxExp[p];

    /* Clean up the primes array allocated by build_primes_upto. */
    free(primes);

    return sum;
}
