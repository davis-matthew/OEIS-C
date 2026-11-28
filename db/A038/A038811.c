/*
 * A038811  Duplicate of A028505.
 * https://oeis.org/A038811
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = pi(100*n), the number of primes <= 100*n (computed by
 *            sieve)
 * Range:     i8 n <= 7, i16 n <= 19, i32 n <= 19, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   build_primes_upto
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/build_primes_upto.h"

static uint64_t *A028505_prime_table = NULL;
static size_t    A028505_prime_cnt   = 0;
static idx_t     A028505_curr_limit  = 0;

static seq_t A028505_a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t limit = n * (idx_t)100;

    if (limit > A028505_curr_limit) {
        if (A028505_prime_table != NULL)
            free(A028505_prime_table);
        build_primes_upto(limit, &A028505_prime_table, &A028505_prime_cnt);
        A028505_curr_limit = limit;
    }

    size_t lo = 0, hi = A028505_prime_cnt;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A028505_prime_table[mid] <= limit)
            lo = mid + 1;
        else
            hi = mid;
    }
    return (seq_t)lo;
}

seq_t a(idx_t n)
{
    return A028505_a(n);
}
