/*
 * A092154  First differences of A092674.
 * https://oeis.org/A092154
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A092674(n+1) - A092674(n), where A092674(n) =
 *            binomial(n+1,2) - Sum_{i=1..n-1} A092674(i)*floor(n/i)
 * Range:     i8 n <= 76, i16 n <= 76, i32 n <= 76, i64 n <= 76, i128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A092674_cache = NULL;
static size_t A092674_cap = 0;
static idx_t A092674_max = 0;

static void A092674_ensure(idx_t n)
{
    if ((size_t)n + 1 <= A092674_cap)
        return;
    size_t new_cap = A092674_cap ? A092674_cap : 64;
    while ((size_t)n + 1 > new_cap)
        new_cap <<= 1;
    seq_t *p = mem_resize(seq_t, A092674_cache, new_cap);
    if (!p)
        abort();
    for (size_t i = A092674_cap; i < new_cap; ++i)
        p[i] = 0;
    A092674_cache = p;
    A092674_cap = new_cap;
}

static seq_t A092674_a(idx_t n)
{
    A092674_ensure(n);
    if (A092674_max < 1) {
        A092674_cache[1] = 0;
        A092674_max = 1;
    }
    for (idx_t m = A092674_max + 1; m <= n; ++m) {
        seq_t val = ((seq_t)m * ((seq_t)m + 1)) / 2;
        for (idx_t j = 1; j < m; ++j)
            val -= A092674_cache[j] * (seq_t)(m / j);
        A092674_cache[m] = val;
    }
    if (n > A092674_max)
        A092674_max = n;
    return A092674_cache[n];
}

seq_t a(idx_t n)
{
    seq_t hi = A092674_a(n + 1);
    seq_t lo = A092674_a(n);
    return hi - lo;
}
