/*
 * A091586  First differences of A090822.
 * https://oeis.org/A091586
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A090822(n+1) - A090822(n), where A090822 is Gijswijt's
 *            sequence (computed by direct simulation)
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A090822_cache = NULL;
static idx_t A090822_len = 0;
static idx_t A090822_cap = 0;

static void A090822_ensure(idx_t needed)
{
    if (A090822_cap >= needed) return;
    idx_t new_cap = A090822_cap ? A090822_cap : 8;
    while (new_cap < needed) new_cap <<= 1;
    seq_t *tmp = mem_resize(seq_t, A090822_cache, new_cap);
    A090822_cache = tmp;
    A090822_cap = new_cap;
}

static void A090822_next(void)
{
    idx_t len = A090822_len;
    A090822_ensure(len + 1);
    seq_t best = 0;
    for (idx_t block_len = 1; block_len <= len; ++block_len) {
        idx_t start = len - block_len;
        idx_t count = 1;
        while (start >= block_len) {
            bool match = true;
            for (idx_t j = 0; j < block_len; ++j) {
                if (A090822_cache[start + j] != A090822_cache[start - block_len + j]) {
                    match = false;
                    break;
                }
            }
            if (!match) break;
            ++count;
            start -= block_len;
        }
        if ((seq_t)count > best) best = (seq_t)count;
    }
    A090822_cache[A090822_len] = best;
    ++A090822_len;
}

static seq_t A090822_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A090822_len < 1) {
        A090822_ensure(2);
        A090822_cache[0] = (seq_t)1;
        A090822_cache[1] = (seq_t)1;
        A090822_len = 2;
    }
    while (A090822_len < n)
        A090822_next();
    return A090822_cache[n - 1];
}

seq_t a(idx_t n)
{
    seq_t hi = A090822_a(n + 1);
    seq_t lo = A090822_a(n);
    return hi - lo;
}
