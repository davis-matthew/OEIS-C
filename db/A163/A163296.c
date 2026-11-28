/*
 * A163296  Absolute value of the Sum_{x=0..A141468(n)} x*(-1)^x.
 * https://oeis.org/A163296
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = |A130472(A141468(n))| = floor((A141468(n)+1)/2); A141468
 *            = 0 together with the nonprimes
 * Range:     u8 n <= 414, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static idx_t *np_cache = NULL;
static size_t np_size = 0;
static size_t np_cap = 0;
static idx_t np_next = 1;

static idx_t A141468_val(idx_t n)
{
    if (np_cache == NULL) {
        np_cap = 64;
        np_cache = (idx_t *)malloc(np_cap * sizeof(idx_t));
        if (!np_cache) abort();
        np_cache[0] = 0;
        np_size = 1;
        np_next = 1;
    }
    while (np_size < (size_t)n) {
        if (!is_prime(np_next)) {
            if (np_size >= np_cap) {
                np_cap *= 2;
                idx_t *t = (idx_t *)realloc(np_cache, np_cap * sizeof(idx_t));
                if (!t) abort();
                np_cache = t;
            }
            np_cache[np_size++] = np_next;
        }
        np_next++;
    }
    return np_cache[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t m = A141468_val(n);
    return (seq_t)((m + 1) / 2);
}
