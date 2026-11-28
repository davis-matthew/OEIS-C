/*
 * A155814  Numbers n with the property that all four polynomials mentioned in
 *          A139414 evaluate at n to composite numbers.
 * https://oeis.org/A155814
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) is the n‑th positive integer n for which the four quadratic
 *            polynomials p1(n) = 4*n^2 - 146*n + 1373 p2(n) = 4*n^2 - 144*n +
 *            1459 p3(n) = 4*n^2 - 142*n + 1301 p4(n) = 4*n^2 - 140*n + 1877
 *            all yield composite values. The function returns the a(n) for n
 *            ≥ 1. It caches previously found terms so...
 * Range:     u8 none, u16 n <= 2, u32 n <= 6776, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-20)
 * Helpers:   is_prime_u128, is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include "../utils/is_prime_u128.h"
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

/* -----------------  Generic primality test ------------------------ */
static bool isPrimeGeneric(seq_t n)
{
    /* all seq_t are unsigned; use the smallest type that fits */
    if ((seq_t)(ULLONG_MAX) >= n) {
        return is_prime_u64((uint64_t)n);
    }
#if defined(__SIZEOF_INT128__)
    return is_prime_u128((__uint128_t)n);
#else
    /* fallback: if seq_t > 64‑bit but no 128‑bit support,
       order the test as simple trial division up to sqrt */
    seq_t limit = 0;
    for (seq_t i = 2; i*i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
#endif
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;   /* undefined for n < 1, never called */

    /* static cache of computed terms */
    static seq_t *cache      = NULL;
    static size_t cache_len  = 0;        /* number of stored terms          */
    static size_t cache_cap  = 0;        /* allocated capacity               */
    static idx_t  next_cand  = 1;        /* next integer to test            */

    /* Grow cache if needed */
    if (n > cache_len) {
        /* Ensure storage */
        if (!cache) {
            cache_cap = 128;
            cache = mem_new(seq_t, cache_cap);
        }
        if (n > cache_cap) {
            while (n > cache_cap)
                cache_cap <<= 1;
            cache = mem_resize(seq_t, cache, cache_cap);
        }

        /* Generate terms until we have at least n of them */
        while (cache_len < (size_t)n) {
            seq_t nn = (seq_t)next_cand;

            seq_t v1 = 4 * nn * nn - 146 * nn + 1373;
            seq_t v2 = 4 * nn * nn - 144 * nn + 1459;
            seq_t v3 = 4 * nn * nn - 142 * nn + 1301;
            seq_t v4 = 4 * nn * nn - 140 * nn + 1877;

            if (isPrimeGeneric(v1) || isPrimeGeneric(v2) ||
                isPrimeGeneric(v3) || isPrimeGeneric(v4)) {
                /* Not valid, skip */
            } else {
                cache[cache_len++] = nn;
            }
            ++next_cand;
        }
    }

    return cache[n - 1];
}
