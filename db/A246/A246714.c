/*
 * A246714  Catalan(n) mod prime(n).
 * https://oeis.org/A246714
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Catalan(n) mod prime(n)
 * Range:     u8 n <= 54, u16 n <= 4798, u32 n <= 6562, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 6261
 * Validated: full, timeout, 6261 terms through n = 6261 (2026-11-20)
 * Helpers:   powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Catalan(n) = binom(2n,n) - binom(2n,n+1) */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/powmod.h"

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

static seq_t binom_mod(idx_t a, idx_t k, seq_t mod)
{
    if (k > a) return 0;
    /* work with the smaller of k and a-k for fewer iterations */
    if (k > a - k) k = a - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i)
    {
        seq_t num = (seq_t)(a - k + i);
        res = (res * num) % mod;
        seq_t inv = powmod((seq_t)i, (uint64_t)mod - 2, mod);
        res = (res * inv) % mod;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t mod = get_prime(n);
    idx_t two_n = 2 * n;

    seq_t c1 = binom_mod(two_n, n, mod);      /* binom(2n,n) modulo P */
    seq_t c2 = binom_mod(two_n, n + 1, mod);  /* binom(2n,n+1) modulo P */

    seq_t res = (c1 >= c2) ? (c1 - c2) : (c1 + mod - c2);
    return res % mod;
}
