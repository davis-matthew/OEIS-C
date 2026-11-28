/*
 * A120523  First differences of successive meta-Fibonacci numbers A120501.
 * https://oeis.org/A120523
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A120501(n) - A120501(n-1), with A120501(0) = 0, where
 *            A120501(1..4) = 1,1,1,2 and A120501(n) =
 *            A120501(n-2-A120501(n-1)) + A120501(n-3-A120501(n-2)) for n > 4
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A120501_cache = NULL;
static idx_t  A120501_len = 0;
static idx_t  A120501_cap = 0;

static void A120501_reserve(idx_t need)
{
    if (need <= A120501_cap)
        return;
    idx_t new_cap = need + need / 2 + 32;
    seq_t *nc = mem_new(seq_t, new_cap + 1);
    for (idx_t i = 1; i <= A120501_len; ++i)
        nc[i] = A120501_cache[i];
    if (A120501_cache)
        mem_free(A120501_cache);
    A120501_cache = nc;
    A120501_cap = new_cap;
}

static seq_t A120501_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (A120501_len == 0) {
        A120501_reserve(4);
        A120501_cache[1] = (seq_t)1;
        A120501_cache[2] = (seq_t)1;
        A120501_cache[3] = (seq_t)1;
        A120501_cache[4] = (seq_t)2;
        A120501_len = 4;
    }
    if (n > A120501_cap)
        A120501_reserve(n);
    while (A120501_len < n) {
        idx_t i = A120501_len + 1;
        seq_t p1 = A120501_cache[i - 1];
        seq_t p2 = A120501_cache[i - 2];
        idx_t idx1 = (i - 2) - (idx_t)p1;
        idx_t idx2 = (i - 3) - (idx_t)p2;
        A120501_cache[i] = A120501_cache[idx1] + A120501_cache[idx2];
        A120501_len = i;
    }
    return A120501_cache[n];
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    seq_t hi = A120501_a(n);
    seq_t lo = A120501_a(n - 1);
    return hi - lo;
}
