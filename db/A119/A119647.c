/*
 * A119647  Duplicate of A092782.
 * https://oeis.org/A119647
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A092782(n); fixed point of the morphism 1->12, 2->13,
 *            3->1, starting from a(1) = 1 (ternary tribonacci word)
 * Range:     i8 n <= 105, i16 n <= 105, i32 n <= 105, i64 n <= 105,
 *            i128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A092782_cache = NULL;
static size_t A092782_len = 0;

static void A092782_expand(idx_t target_len)
{
    if (A092782_cache == NULL) {
        A092782_cache = mem_new(seq_t, 1);
        if (A092782_cache == NULL) abort();
        A092782_cache[0] = (seq_t)1;
        A092782_len = 1;
    }

    while (A092782_len < (size_t)target_len) {
        size_t new_cap = A092782_len * 2 + 4;
        seq_t *new_cache = mem_new(seq_t, new_cap);
        if (new_cache == NULL) abort();

        size_t pos = 0;
        for (size_t i = 0; i < A092782_len; ++i) {
            seq_t s = A092782_cache[i];
            if (s == (seq_t)1) {
                new_cache[pos++] = (seq_t)1;
                new_cache[pos++] = (seq_t)2;
            } else if (s == (seq_t)2) {
                new_cache[pos++] = (seq_t)1;
                new_cache[pos++] = (seq_t)3;
            } else {
                new_cache[pos++] = (seq_t)1;
            }
        }

        mem_free(A092782_cache);
        A092782_cache = new_cache;
        A092782_len = pos;
    }
}

static seq_t A092782_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A092782_expand(n);
    return A092782_cache[n - 1];
}

seq_t a(idx_t n)
{
    return A092782_a(n);
}
