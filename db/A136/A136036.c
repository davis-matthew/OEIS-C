/*
 * A136036  a(n) = A063882(n+1) - A063882(n).
 * https://oeis.org/A136036
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A063882(n+1) - A063882(n), where A063882(n) = A063882(n -
 *            A063882(n-1)) + A063882(n - A063882(n-4)), A063882(1) = ... =
 *            A063882(4) = 1
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A136036_vals = NULL;
static size_t A136036_cap = 0;
static idx_t A136036_max = 0;

static void A136036_extend(idx_t n)
{
    if (n <= A136036_max) return;
    size_t need = (size_t)n + 1;
    if (A136036_cap < need) {
        size_t nc = A136036_cap ? A136036_cap : 16;
        while (nc < need) nc <<= 1;
        seq_t *tmp = mem_resize(seq_t, A136036_vals, nc);
        if (tmp == NULL) abort();
        A136036_vals = tmp;
        A136036_cap = nc;
    }
    for (idx_t i = A136036_max + 1; i <= n; ++i) {
        if (i <= 4) {
            A136036_vals[(size_t)i] = (seq_t)1;
        } else {
            idx_t i1 = i - (idx_t)A136036_vals[(size_t)(i - 1)];
            idx_t i4 = i - (idx_t)A136036_vals[(size_t)(i - 4)];
            A136036_vals[(size_t)i] = A136036_vals[(size_t)i1] + A136036_vals[(size_t)i4];
        }
    }
    A136036_max = n;
}

seq_t a(idx_t n)
{
    A136036_extend(n + 1);
    return A136036_vals[(size_t)(n + 1)] - A136036_vals[(size_t)n];
}
