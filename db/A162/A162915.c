/*
 * A162915  Absolute values of the first differences of A162908.
 * https://oeis.org/A162915
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = |A162908(n+1) - A162908(n)|, where A162908(2k-1),
 *            A162908(2k) are the two central divisors of the k-th non-square
 *            composite
 * Range:     u8 n <= 75, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 93 (2026-11-21)
 * Helpers:   ipow_i32, is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

#include "../utils/ipow_i32.h"
#include "../utils/is_prime.h"
#include "../utils/mem.h"

static inline seq_t A162915_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t *A162915_cache = NULL;
static size_t A162915_len = 0;
static size_t A162915_cap = 0;
static idx_t  A162915_next = 6;

static inline bool A162915_is_square(seq_t x)
{
    seq_t r = A162915_floor_sqrt(x);
    return r * r == x;
}

static void A162915_ensure(size_t need)
{
    while (A162915_len < need) {
        for (;;) {
            idx_t cand = A162915_next;
            ++A162915_next;
            if (!is_prime(cand) && !A162915_is_square((seq_t)cand)) {
                if (A162915_len == A162915_cap) {
                    size_t new_cap = A162915_cap ? A162915_cap * 2 : 16;
                    seq_t *tmp = mem_resize(seq_t, A162915_cache, new_cap);
                    if (!tmp) exit(1);
                    A162915_cache = tmp;
                    A162915_cap = new_cap;
                }
                A162915_cache[A162915_len++] = (seq_t)cand;
                break;
            }
        }
    }
}

static seq_t A162908_a(idx_t n)
{
    if (n == 0) return 0;
    size_t k = (size_t)((n + 1) / 2);
    A162915_ensure(k);
    seq_t m = A162915_cache[k - 1];

    seq_t sqrt_m = A162915_floor_sqrt(m);
    seq_t d = 1;
    for (idx_t i = (idx_t)sqrt_m; i >= 1; --i) {
        if (m % (seq_t)i == 0) {
            d = (seq_t)i;
            break;
        }
        if (i == 1) break;
    }
    seq_t e = m / d;
    return (n & 1) ? d : e;
}

seq_t a(idx_t n)
{
    seq_t x = A162908_a(n);
    seq_t y = A162908_a(n + 1);
    return (x >= y) ? (x - y) : (y - x);
}
