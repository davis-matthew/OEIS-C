/*
 * A304100  a(n) = A003602(A048679(n)).
 * https://oeis.org/A304100
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003602(A048679(n)); A048679: b(0)=0, b(1)=1, b(n+1) =
 *            min{(floor(b(n)/2)+1)*2^k not yet used} (iterative search)
 * Range:     u8 n <= 54, u16 n <= 2583, u32 n <= 17710, u64 n <= 17710,
 *            u128 n <= 17710, big any n
 * Validated: full, pass, 17710 terms through n = 17710 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A304100_cache = NULL;
static size_t A304100_size = 0;
static size_t A304100_cap = 0;

static void A304100_append(seq_t value) {
    if (A304100_size == A304100_cap) {
        size_t new_cap = A304100_cap ? A304100_cap * 2 : 16;
        seq_t *p = mem_resize(seq_t, A304100_cache, new_cap);
        if (!p) abort();
        A304100_cache = p;
        A304100_cap = new_cap;
    }
    A304100_cache[A304100_size++] = value;
}

static int A304100_used(seq_t value) {
    for (size_t i = 0; i < A304100_size; ++i)
        if (A304100_cache[i] == value) return 1;
    return 0;
}

static void A304100_ensure(idx_t n) {
    size_t target = (size_t)n;
    while (A304100_size <= target) {
        seq_t v;
        if (A304100_size == 0) {
            v = 0;
        } else {
            seq_t prev = A304100_cache[A304100_size - 1];
            seq_t c = (prev >> 1) + 1;
            while (A304100_used(c)) c <<= 1;
            v = c;
        }
        A304100_append(v);
    }
}

seq_t a(idx_t n) {
    A304100_ensure(n);
    seq_t m = A304100_cache[(size_t)n];
    while ((m & 1) == 0) m >>= 1;
    return (m + 1) >> 1;
}
