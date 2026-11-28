/*
 * A117344  Duplicate of A117204.
 * https://oeis.org/A117344
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th squarefree k such that 2*k+1 is also squarefree
 *            (duplicate of A117204); computed by a search
 * Range:     i8 n <= 35, i16 n <= 47, i32 n <= 47, i64 n <= 47, i128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   is_squarefree, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_squarefree.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *terms = NULL;
    static size_t capacity = 0;
    static idx_t count = 0;
    static idx_t last_checked = 0;

    if (terms == NULL) {
        capacity = 16;
        terms = mem_resize(seq_t, NULL, capacity);
    }

    if ((size_t)n > capacity) {
        while (capacity < (size_t)n)
            capacity *= 2;
        terms = mem_resize(seq_t, terms, capacity);
    }

    while (count < n) {
        last_checked++;
        seq_t k = (seq_t)last_checked;
        if (is_squarefree(k) && is_squarefree(k * (seq_t)2 + (seq_t)1)) {
            terms[count++] = k;
        }
    }

    return terms[n - 1];
}
