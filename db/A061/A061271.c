/*
 * A061271  Duplicate of A061269.
 * https://oeis.org/A061271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th square whose digits are all 1, 4 or 9 and whose
 *            digit sum is a square (search over squares)
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 6, i64 n <= 6, i128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A061269_a(idx_t n)
{
    if (n < 1u) return (seq_t)0;

    static seq_t *cache = NULL;
    static size_t cache_len = 0;
    static size_t cache_cap = 0;
    static idx_t root = 1;

    static bool is_sq[400];
    static bool table_done = false;
    if (!table_done) {
        for (int i = 0; i * i < 400; ++i) is_sq[i * i] = true;
        table_done = true;
    }

    if (cache == NULL) {
        cache_cap = 16;
        cache_len = 0;
        cache = mem_new(seq_t, cache_cap);
    }

    while (cache_len < n) {
        seq_t sq = (seq_t)root * (seq_t)root;
        seq_t t = sq;
        unsigned int sum = 0;
        bool ok = true;
        while (t > (seq_t)0) {
            unsigned int d = (unsigned int)(t % (seq_t)10);
            if (d != 1 && d != 4 && d != 9) { ok = false; break; }
            sum += d;
            t /= (seq_t)10;
        }
        if (ok && sum < 400 && is_sq[sum]) {
            if (cache_len == cache_cap) {
                cache_cap *= 2;
                cache = mem_resize(seq_t, cache, cache_cap);
            }
            cache[cache_len++] = sq;
        }
        ++root;
    }
    return cache[n - 1];
}

seq_t a(idx_t n)
{
    return A061269_a(n);
}
