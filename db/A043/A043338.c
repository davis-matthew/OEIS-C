/*
 * A043338  Duplicate of A023711.
 * https://oeis.org/A043338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th number with exactly two 1's in its base-4 expansion
 *            (duplicate of A023711); computed by search with a cache
 * Range:     i8 n <= 20, i16 n <= 20, i32 n <= 20, i64 n <= 20, i128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cache_len = 0;
    static size_t cache_cap = 0;
    static seq_t next_start = 0;

    if (n == 0) return 0;
    if (cache == NULL) {
        cache_cap = 16;
        cache = mem_new(seq_t, cache_cap);
    }
    while (cache_len < (size_t)n) {
        seq_t x = next_start;
        seq_t t = x;
        int ones = 0;
        while (t > 0) {
            if ((t % 4) == 1) {
                ++ones;
                if (ones > 2) break;
            }
            t /= 4;
        }
        if (ones == 2) {
            if (cache_len >= cache_cap) {
                cache_cap *= 2;
                cache = mem_resize(seq_t, cache, cache_cap);
            }
            cache[cache_len++] = x;
        }
        next_start = x + 1;
    }
    return cache[n - 1];
}
