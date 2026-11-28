/*
 * A174218  a(n) = a(n-1) + (-1)^(n + [A087655(n) mod 3 == 1])*n with a(0)=1,
 *          a(1)=0 where [] is the Iverson bracket.
 * https://oeis.org/A174218
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, less
 * Formula:   a(n) = a(n-1) + (-1)^(n + [A087655(n) mod 3 == 1])*n, a(0)=1,
 *            a(1)=0
 * Range:     i8 n <= 47, i16 n <= 64, i32 n <= 64, i64 n <= 64, i128 n <= 64,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A087655_cache = NULL;
static size_t A087655_cap = 0;

static void A087655_ensure_cap(idx_t n)
{
    if ((size_t)n + 1 <= A087655_cap) return;
    size_t newcap = A087655_cap ? A087655_cap * 2 : 16;
    while (newcap <= (size_t)n + 1) newcap <<= 1;
    seq_t *tmp = mem_resize(seq_t, A087655_cache, newcap);
    if (!tmp) abort();
    mem_set(tmp + A087655_cap, 0, (newcap - A087655_cap) * sizeof(seq_t));
    A087655_cache = tmp;
    A087655_cap = newcap;
}

static seq_t A087655_a(idx_t n)
{
    if (n == 0) return 1;
    A087655_ensure_cap(n);
    if (A087655_cache[n] != 0) return A087655_cache[n];
    if (n <= 3) {
        A087655_cache[n] = 1;
        return 1;
    }
    seq_t v1 = A087655_a(n - 1);
    seq_t v2 = A087655_a(n - 2);
    seq_t v3 = A087655_a(n - 3);
    seq_t n_val = (seq_t)n;
    seq_t d1 = v1 > n_val ? v1 - n_val : n_val - v1;
    seq_t d2 = v2 > n_val ? v2 - n_val : n_val - v2;
    seq_t d3 = v3 > n_val ? v3 - n_val : n_val - v3;
    seq_t result = A087655_a((idx_t)d1) + A087655_a((idx_t)d2) + A087655_a((idx_t)d3);
    A087655_ensure_cap(n);
    A087655_cache[n] = result;
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    seq_t s = 0;
    for (idx_t k = 2; k <= n; k++) {
        /* ensure A087655 is filled incrementally to avoid deep recursion */
        seq_t v = A087655_a(k);
        int b = ((v % 3) == 1) ? 1 : 0;
        if ((((unsigned)(k & 1)) + (unsigned)b) % 2 == 0)
            s += (seq_t)k;
        else
            s -= (seq_t)k;
    }
    return s;
}
