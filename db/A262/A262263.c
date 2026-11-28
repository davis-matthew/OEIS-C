/*
 * A262263  Duplicate of A072987.
 * https://oeis.org/A262263
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(1) = a(2) = 1, a(n) = (a(n-1) mod (n-1)) + (a(n-2) mod (n-2))
 *            for n >= 3 (duplicate of A072987)
 * Range:     i8 n <= 64, i16 n <= 64, i32 n <= 64, i64 n <= 64, i128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A072987_cache = NULL;
static idx_t  A072987_cache_size = 0;
static idx_t  A072987_last = 0;

static void A072987_ensure(idx_t n)
{
    if (A072987_cache_size > n) return;
    idx_t new_size = A072987_cache_size ? A072987_cache_size * 2 : 1;
    if (new_size <= n) new_size = n + 1;
    seq_t *tmp = mem_resize(seq_t, A072987_cache, (size_t)new_size);
    if (!tmp) exit(1);
    A072987_cache = tmp;
    A072987_cache_size = new_size;
}

static void A072987_compute(idx_t n)
{
    while (A072987_last < n) {
        ++A072987_last;
        if (A072987_last == 1 || A072987_last == 2) {
            A072987_cache[A072987_last] = (seq_t)1;
            continue;
        }
        seq_t m1 = A072987_cache[A072987_last - 1] % (seq_t)(A072987_last - 1);
        seq_t m2 = A072987_cache[A072987_last - 2] % (seq_t)(A072987_last - 2);
        A072987_cache[A072987_last] = m1 + m2;
    }
}

static seq_t A072987_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A072987_ensure(n);
    A072987_compute(n);
    return A072987_cache[n];
}

seq_t a(idx_t n)
{
    return A072987_a(n);
}
