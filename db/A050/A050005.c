/*
 * A050005  a(n) = position of n in A050004.
 * https://oeis.org/A050005
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of n in A050004, where A050004 is b(1) = 1, b(k)
 *            = floor(b(k-1)/2) if that is not 0 or among b(1..k-2), else
 *            5*b(k-1); computed by generating A050004 until n appears
 * Range:     u8 n <= 8, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A050005_cache = NULL;
static size_t A050005_len = 0;
static size_t A050005_cap = 0;

static void A050005_push(seq_t v) {
    if (A050005_len == A050005_cap) {
        size_t cap = A050005_cap ? A050005_cap * 2 : 64;
        seq_t *p = mem_resize(seq_t, A050005_cache, cap);
        if (!p) abort();
        A050005_cache = p;
        A050005_cap = cap;
    }
    A050005_cache[A050005_len++] = v;
}

static void A050005_extend(void) {
    if (A050005_len == 0) {
        A050005_push((seq_t)1);
        return;
    }
    seq_t prev = A050005_cache[A050005_len - 1];
    seq_t cand = prev / (seq_t)2;
    bool mul = false;
    if (cand == (seq_t)0) {
        mul = true;
    } else {
        for (size_t j = 0; j + 1 < A050005_len; ++j) {
            if (A050005_cache[j] == cand) { mul = true; break; }
        }
    }
    A050005_push(mul ? (seq_t)5 * prev : cand);
}

seq_t a(idx_t n) {
    seq_t target = (seq_t)n;
    size_t i = 0;
    for (;;) {
        while (i < A050005_len) {
            if (A050005_cache[i] == target) return (seq_t)(i + 1);
            ++i;
        }
        A050005_extend();
    }
}
