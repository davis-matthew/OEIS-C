/*
 * A175482  a(n) = lesser prime factor of A175461(n).
 * https://oeis.org/A175482
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = lesser prime factor of A175461(n), where A175461 lists
 *            the semiprimes of the form 8k+5. The code finds them by
 *            trial-division search and caches the results
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *lp_cache = NULL;
static size_t lp_count = 0;
static size_t lp_cap = 0;
static uint64_t next_m = 5;

static int lp_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t lp_smallest_factor(uint64_t x)
{
    if (x % 2 == 0) return 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return d;
    return 0; /* prime */
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (lp_count < (size_t)n) {
        uint64_t m = next_m;
        next_m += 8;
        uint64_t p = lp_smallest_factor(m);
        if (p == 0) continue;
        uint64_t q = m / p;
        if (!lp_is_prime(q)) continue;
        if (lp_count == lp_cap) {
            lp_cap = lp_cap ? lp_cap * 2 : 1024;
            lp_cache = (uint64_t *)realloc(lp_cache, lp_cap * sizeof(uint64_t));
        }
        lp_cache[lp_count++] = p;
    }
    return (seq_t)lp_cache[n - 1];
}
