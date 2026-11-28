/*
 * A151756  The rows of (A151755 written as a triangle) converge to this
 *          sequence.
 * https://oeis.org/A151756
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A151755(n) + A151755(n+1), where A151755(m) = 0 for m
 *            <= 4 and, for m >= 5 with m = 2^i + j, 0 <= j < 2^i, A151755(m)
 *            = 2*A151755(j) + A151755(j+1) + [j = 2^i - 1]
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 97 (2026-11-21)
 * Helpers:   ilog2_idx, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/ilog2_idx.h"
#include "../utils/mem.h"

static seq_t *A151755_cache = NULL;
static idx_t A151755_computed = 0;

static void A151755_fill(idx_t n)
{
    if (n < A151755_computed) return;
    idx_t new_size = n + 1;
    if (new_size < 32) new_size = 32;
    seq_t *nc = mem_new(seq_t, (size_t)new_size);
    for (idx_t i = 0; i < A151755_computed; ++i)
        nc[i] = A151755_cache[i];
    if (A151755_cache) mem_free(A151755_cache);
    A151755_cache = nc;
    for (idx_t k = A151755_computed; k <= n; ++k) {
        if (k <= 4) {
            A151755_cache[k] = (seq_t)0;
        } else {
            idx_t i = ilog2_idx(k);
            idx_t p = ((idx_t)1) << i;
            idx_t j = k - p;
            seq_t v = A151755_cache[j];
            v += v;
            v += A151755_cache[j + 1];
            if (j == p - 1) v += (seq_t)1;
            A151755_cache[k] = v;
        }
    }
    A151755_computed = n + 1;
}

seq_t a(idx_t n)
{
    A151755_fill(n + 1);
    seq_t v = A151755_cache[n];
    v += v;
    v += A151755_cache[n + 1];
    return v;
}
