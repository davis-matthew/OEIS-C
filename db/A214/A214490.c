/*
 * A214490  Smallest integer k such that prime(n+1) = floor(prime(n)/sin(k)).
 * https://oeis.org/A214490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) is the smallest integer k such that * prime(n+1) = ⌊
 *            prime(n) / sin(k) ⌋, k in radians
 * Range:     u8 n <= 36, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 896 terms through n = 1000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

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

seq_t a(idx_t n)
{
    /* Retrieve the nth and (n+1)th primes. */
    uint32_t p = get_prime(n);       /* prime(n) */
    uint32_t q = get_prime(n + 1);   /* prime(n+1) */

    /* Search for the smallest integer k ≥ 1 satisfying the condition. */
    for (idx_t k = 1;; ++k) {
        /* long double: in double, sin(k) for k ~ 1e4 is not accurate enough
           to fix floor(p / sin k) (a(154) came out 15791, not 16501); a
           negative quotient is compared as such, not cast to unsigned */
        long double s = sinl((long double)k);
        if (s <= 0.0L)
            continue;
        long double val = floorl((long double)p / s);
        if (val == (long double)q)
            return (seq_t)k;   /* found the smallest k */
    }
}
