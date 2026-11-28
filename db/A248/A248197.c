/*
 * A248197  Least positive integer m such that m + n divides prime(prime(m)) +
 *          prime(prime(n)).
 * https://oeis.org/A248197
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest positive m such that (m + n) divides
 *            prime(prime(m)) + prime(prime(n)), where prime(k) is the k‑th
 *            prime (prime(1)=2)
 * Range:     u8 n <= 4, u16 n <= 76, u32 n <= 2478, u64 n <= 2478,
 *            u128 n <= 2478, big n <= 2478
 * Validated: full, timeout, 2478 terms through n = 2478 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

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

static inline seq_t prime_of_prime(idx_t k)
{
    /* k >= 1; get_prime returns the k-th prime (uint32_t) */
    uint32_t p1 = get_prime(k);      /* 1st prime index -> 2, etc. */
    uint32_t p2 = get_prime(p1);     /* second prime index */
    return (seq_t)p2;
}

seq_t a(idx_t n)
{
    /* n is 1‑based index; return minimal positive m */
    if (n == 0) return 0;   /* undefined, but prevents accidental use */

    seq_t pp_n = prime_of_prime(n);

    for (idx_t m = 1; ; ++m)
    {
        seq_t pp_m = prime_of_prime(m);
        seq_t sum   = pp_m + pp_n;
        seq_t div   = (seq_t)(n + m);

        if ((sum % div) == 0)
            return (seq_t)m;
    }
}
