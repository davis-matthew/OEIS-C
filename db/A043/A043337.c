/*
 * A043337  Duplicate of A023710.
 * https://oeis.org/A043337
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th positive integer with exactly one digit 1 in base 4
 *            (search with memoisation; same as A023710)
 * Range:     i8 n <= 22, i16 n <= 22, i32 n <= 22, i64 n <= 22, i128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A023710_a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cache_cap = 0, cache_len = 0;
    static seq_t cand = 1;

    while (cache_len < (size_t)n)
    {
        if (cache_len == cache_cap)
        {
            size_t new_cap = (cache_cap == 0) ? 64 : cache_cap << 1;
            seq_t *tmp = mem_resize(seq_t, cache, new_cap);
            if (!tmp)
                return 0;
            cache = tmp;
            cache_cap = new_cap;
        }
        for (;; ++cand)
        {
            seq_t x = cand;
            int cnt1 = 0;
            while (x != 0)
            {
                if ((x & 3) == 1)
                {
                    ++cnt1;
                    if (cnt1 > 1) break;
                }
                x >>= 2;
            }
            if (cnt1 == 1)
            {
                cache[cache_len++] = cand;
                ++cand;
                break;
            }
        }
    }
    return cache[(size_t)(n - 1)];
}

seq_t a(idx_t n)
{
    return A023710_a(n);
}
