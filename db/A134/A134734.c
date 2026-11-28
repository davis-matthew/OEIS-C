/*
 * A134734  First differences of A084662.
 * https://oeis.org/A134734
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A084662(n+1) - A084662(n) = gcd(A084662(n), n+1), where
 *            A084662(1) = 4, A084662(n) = A084662(n-1) + gcd(A084662(n-1), n)
 * Range:     u8 n <= 100, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A134734_gcd(seq_t x, seq_t y)
{
    while (y != (seq_t)0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t  *A134734_cache = NULL;
static size_t  A134734_size  = 0;
static idx_t   A134734_len   = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    if (A134734_len == 0) {
        A134734_size = 2;
        A134734_cache = mem_new(seq_t, A134734_size);
        A134734_cache[0] = (seq_t)0;
        A134734_cache[1] = (seq_t)4;
        A134734_len = 1;
    }

    if ((idx_t)A134734_size <= n) {
        size_t new_size = (size_t)n + 2;
        seq_t *tmp = mem_resize(seq_t, A134734_cache, new_size);
        if (!tmp) {
            mem_free(A134734_cache);
            A134734_cache = NULL;
            A134734_len = 0;
            A134734_size = 0;
            return (seq_t)0;
        }
        A134734_cache = tmp;
        A134734_size = new_size;
    }

    if (n > A134734_len) {
        for (idx_t i = A134734_len + 1; i <= n; ++i) {
            seq_t prev = A134734_cache[i - 1];
            A134734_cache[i] = prev + A134734_gcd(prev, (seq_t)i);
        }
        A134734_len = n;
    }

    return A134734_gcd(A134734_cache[n], (seq_t)n + 1);
}
