/*
 * A260933  Lexicographically smallest permutation of the natural numbers,
 *          such that a(n)+n and a(n)+n+1 are both composite numbers.
 * https://oeis.org/A260933
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 253, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Greedy: a(n) is the least m >= 1 not used by a(1..n-1) with m+n and
   m+n+1 both composite; this gives the lexicographically least such
   permutation and reproduces every b-file term. (The old code paired n with
   its partner, assuming an involution, and differs from a(254) on.) */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime.h"

static idx_t *A260933_v = NULL;      /* A260933_v[i] = a(i) */
static bool *A260933_used = NULL;    /* values taken */
static size_t A260933_n = 0;         /* terms computed */
static size_t A260933_cap = 0, A260933_ucap = 0;

static void A260933_grow_used(size_t need)
{
    size_t c = A260933_ucap ? A260933_ucap : 64, i;
    if (need < A260933_ucap) return;
    while (c <= need) c <<= 1;
    A260933_used = (bool *)realloc(A260933_used, c * sizeof(bool));
    if (!A260933_used) abort();
    for (i = A260933_ucap; i < c; i++) A260933_used[i] = false;
    A260933_ucap = c;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if ((size_t)n >= A260933_cap) {
        size_t c = A260933_cap ? A260933_cap : 64;
        while (c <= (size_t)n) c <<= 1;
        A260933_v = (idx_t *)realloc(A260933_v, c * sizeof(idx_t));
        if (!A260933_v) abort();
        A260933_cap = c;
    }
    while (A260933_n < (size_t)n) {
        idx_t i = (idx_t)(A260933_n + 1), m = 1;
        for (;; m++) {
            A260933_grow_used((size_t)m);
            if (A260933_used[m]) continue;
            if (!is_prime(i + m) && !is_prime(i + m + 1)) break;
        }
        A260933_used[m] = true;
        A260933_v[i] = m;
        A260933_n++;
    }
    return (seq_t)A260933_v[n];
}
