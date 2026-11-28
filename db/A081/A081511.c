/*
 * A081511  Duplicate of A030283.
 * https://oeis.org/A081511
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(0) = 0; a(n) = smallest number > a(n-1) sharing no digit with
 *            a(n-1) (same as A030283); for n > 29, a(n) = a(n-2) + 10*a(n-8)
 *            - 10*a(n-10)
 * Range:     i8 n <= 19, i16 n <= 24, i32 n <= 24, i64 n <= 24, i128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static inline bool A030283_uses_banned(seq_t x, uint16_t banned)
{
    if (x == 0)
        return (banned & 1);
    while (x > 0) {
        int d = (int)(x % 10);
        if (banned & (1 << d))
            return true;
        x /= 10;
    }
    return false;
}

static seq_t *A030283_cache = NULL;
static size_t A030283_cache_len = 0;
static size_t A030283_cache_cap = 0;

static inline void A030283_ensure_cache(size_t up_to)
{
    if (up_to < A030283_cache_len)
        return;
    size_t new_cap = (A030283_cache_cap == 0) ? 8 : A030283_cache_cap;
    while (new_cap <= up_to)  new_cap <<= 1;
    seq_t *tmp = mem_resize(seq_t, A030283_cache, new_cap);
    if (!tmp) exit(EXIT_FAILURE);
    A030283_cache = tmp;
    A030283_cache_cap = new_cap;
}

static inline seq_t A030283_next_from(const seq_t prev)
{
    uint16_t banned = 0;
    seq_t v = prev;
    if (v == 0)
        banned = 1;
    else {
        while (v > 0) {
            banned |= 1 << (int)(v % 10);
            v /= 10;
        }
    }

    seq_t cand = prev + 1;
    for (;;) {
        if (!A030283_uses_banned(cand, banned))
            return cand;
        cand++;
    }
}

static seq_t A030283_a(idx_t n)
{
    size_t idx = (size_t)n;
    A030283_ensure_cache(idx + 1);

    if (n < A030283_cache_len)
        return A030283_cache[idx];

    if (A030283_cache_len == 0) {
        A030283_cache[0] = (seq_t)0;
        A030283_cache_len = 1;
    }

    for (size_t i = A030283_cache_len; i <= idx; ++i) {
        if (i <= 29) {
            A030283_cache[i] = A030283_next_from(A030283_cache[i - 1]);
        } else {
            A030283_cache[i] = A030283_cache[i - 2] + 10 * A030283_cache[i - 8] - 10 * A030283_cache[i - 10];
        }
    }
    A030283_cache_len = idx + 1;
    return A030283_cache[idx];
}

seq_t a(idx_t n)
{
    return A030283_a(n);
}
