/*
 * A049045  Domain of A049044.
 * https://oeis.org/A049045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer k such that 0!+1!+...+(m-1)! == 0
 *            (mod k) for some m (i.e. A013584(k) > 0); found by a search with
 *            memoized term list
 * Range:     u8 n <= 49, u16 n <= 6462, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A049045_terms = 0;
static uint64_t A049045_count = 0;
static uint64_t A049045_cap = 0;
static uint64_t A049045_next = 1;

static bool A049045_member(uint64_t n)
{
    uint64_t sum = 0;
    uint64_t fact = 1 % n;
    for (uint64_t m = 1; m <= n; ++m) {
        sum += fact;
        if (sum >= n) sum -= n;
        if (sum == 0) return true;
        fact = (fact * m) % n;
        if (fact == 0) return false; /* sum is constant from here on */
    }
    return false;
}

seq_t a(idx_t n)
{
    while (A049045_count < (uint64_t)n) {
        if (A049045_member(A049045_next)) {
            if (A049045_count == A049045_cap) {
                A049045_cap = A049045_cap ? A049045_cap * 2 : 1024;
                A049045_terms = (uint64_t *)realloc(A049045_terms, A049045_cap * sizeof(uint64_t));
            }
            A049045_terms[A049045_count++] = A049045_next;
        }
        A049045_next++;
    }
    return (seq_t)A049045_terms[n - 1];
}
