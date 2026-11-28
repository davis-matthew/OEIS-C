/*
 * A295561  Prefixal-derivation of A092782.
 * https://oeis.org/A295561
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = image of the fixed point of A092782 under the morphism
 *            1->123, 2->12, 3->1 (concatenate the blocks, read term n)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A092782_cache = NULL;
static size_t A092782_len = 0;

static void A092782_expand(idx_t target_len)
{
    if (A092782_cache == NULL) {
        A092782_cache = mem_new(seq_t, 1);
        if (A092782_cache == NULL) abort();
        A092782_cache[0] = (seq_t)1;
        A092782_len = 1;
    }
    while (A092782_len < (size_t)target_len) {
        size_t new_cap = A092782_len * 2 + 4;
        seq_t *nc = mem_new(seq_t, new_cap);
        if (nc == NULL) abort();
        size_t pos = 0;
        for (size_t i = 0; i < A092782_len; ++i) {
            seq_t s = A092782_cache[i];
            if (s == (seq_t)1) {
                nc[pos++] = (seq_t)1;
                nc[pos++] = (seq_t)2;
            } else if (s == (seq_t)2) {
                nc[pos++] = (seq_t)1;
                nc[pos++] = (seq_t)3;
            } else {
                nc[pos++] = (seq_t)1;
            }
        }
        mem_free(A092782_cache);
        A092782_cache = nc;
        A092782_len = pos;
    }
}

static seq_t A092782_a(idx_t n)
{
    if (n <= 0) return (seq_t)0;
    A092782_expand(n);
    return A092782_cache[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t target = n - 1;
    idx_t pos = 0;
    for (idx_t i = 1; ; ++i) {
        seq_t s = A092782_a(i);
        idx_t len = (s == (seq_t)1) ? 3 : ((s == (seq_t)2) ? 2 : 1);
        if (target < pos + len) {
            return (seq_t)(target - pos + 1);
        }
        pos += len;
    }
}
