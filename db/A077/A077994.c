/*
 * A077994  Duplicate of A077843.
 * https://oeis.org/A077994
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 2*a(n-1) + 2*a(n-2) + 2*a(n-3) for n>=3, a(0)=1, a(1)=1,
 *            a(2)=4 (g.f. (1-x)/(1-2x-2x^2-2x^3))
 * Range:     i8 n <= 5, i16 n <= 10, i32 n <= 15, i64 n <= 15, i128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A077843_cache = NULL;
static idx_t A077843_capacity = 0;
static idx_t A077843_size = 0;

static void A077843_ensure(idx_t n)
{
    if (n < A077843_size) return;

    if (A077843_capacity == 0) {
        A077843_capacity = 4;
        A077843_cache = mem_new(seq_t, A077843_capacity);
    }

    while (A077843_size <= n) {
        if (A077843_size >= A077843_capacity) {
            A077843_capacity <<= 1;
            A077843_cache = mem_resize(seq_t, A077843_cache, A077843_capacity);
        }

        seq_t term;
        if (A077843_size == 0) {
            term = 1;
        } else if (A077843_size == 1) {
            term = 1;
        } else if (A077843_size == 2) {
            term = 4;
        } else {
            term = A077843_cache[A077843_size - 1] * 2
                 + A077843_cache[A077843_size - 2] * 2
                 + A077843_cache[A077843_size - 3] * 2;
        }
        A077843_cache[A077843_size++] = term;
    }
}

static seq_t A077843_a(idx_t n)
{
    A077843_ensure(n);
    return A077843_cache[n];
}

seq_t a(idx_t n)
{
    return A077843_a(n);
}
