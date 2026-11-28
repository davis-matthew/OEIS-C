/*
 * A181159  First occurrence of n in A181157.
 * https://oeis.org/A181159
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least index m with A181157(m) = n; computed by generating
 *            A181157 (greedy suffix-count rule) until n first appears
 * Range:     u8 n <= 17, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

static size_t A181159_cap = 0;
static idx_t A181159_cur = 0;
static idx_t *A181159_suffix = NULL;  /* suffix[k] = # terms so far >= k */
static idx_t *A181159_first = NULL;   /* first[v] = first index where value v occurs */

static void A181159_grow(size_t need)
{
    if (need <= A181159_cap)
        return;
    size_t nc = A181159_cap ? A181159_cap : 1024;
    while (nc < need)
        nc *= 2;
    A181159_suffix = (idx_t *)realloc(A181159_suffix, nc * sizeof(idx_t));
    A181159_first = (idx_t *)realloc(A181159_first, nc * sizeof(idx_t));
    for (size_t i = A181159_cap; i < nc; ++i) {
        A181159_suffix[i] = 0;
        A181159_first[i] = 0;
    }
    A181159_cap = nc;
}

static void A181159_step(void)
{
    idx_t cur = A181159_cur + 1;
    A181159_grow((size_t)cur + 2);
    idx_t v = cur;
    for (idx_t k = 2; k <= cur; ++k) {
        idx_t bound = cur / k;
        if (A181159_suffix[k] > bound - 1) {
            v = k - 1;
            break;
        }
    }
    if (A181159_first[v] == 0)
        A181159_first[v] = cur;
    for (idx_t k = 2; k <= v; ++k)
        A181159_suffix[k] += 1;
    A181159_cur = cur;
}

seq_t a(idx_t n)
{
    for (;;) {
        if ((size_t)n < A181159_cap && A181159_first[n] != 0)
            return (seq_t)A181159_first[n];
        A181159_step();
    }
}
