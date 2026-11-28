/*
 * A191146  Integers in (2+A191113)/3; contains A191113 as a proper
 *          subsequence.
 * https://oeis.org/A191146
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (2+x)/3 over the terms x of A191113 (in increasing order)
 *            with x == 1 (mod 3); A191113: a(1)=1, and x in set => 3x-2, 4x-2
 *            in set
 * Range:     u8 n <= 10, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191113_cache = NULL;
static size_t A191113_cache_cap = 0;
static size_t A191113_cache_len = 0;

static void A191113_grow_cache(void) {
    size_t new_cap = A191113_cache_cap ? A191113_cache_cap * 2 : 64;
    seq_t *tmp = mem_resize(seq_t, A191113_cache, new_cap);
    if (!tmp) abort();
    A191113_cache = tmp;
    A191113_cache_cap = new_cap;
}

static seq_t *A191113_heap = NULL;
static size_t A191113_heap_cap = 0;
static size_t A191113_heap_len = 0;

static void A191113_grow_heap(void) {
    size_t new_cap = A191113_heap_cap ? A191113_heap_cap * 2 : 64;
    seq_t *tmp = mem_resize(seq_t, A191113_heap, new_cap);
    if (!tmp) abort();
    A191113_heap = tmp;
    A191113_heap_cap = new_cap;
}

static void A191113_heap_push(seq_t val) {
    if (A191113_heap_len == A191113_heap_cap) A191113_grow_heap();
    A191113_heap[A191113_heap_len++] = val;
    size_t i = A191113_heap_len - 1;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A191113_heap[p] <= A191113_heap[i]) break;
        seq_t tmp = A191113_heap[p]; A191113_heap[p] = A191113_heap[i]; A191113_heap[i] = tmp;
        i = p;
    }
}

static seq_t A191113_heap_pop(void) {
    seq_t res = A191113_heap[0];
    A191113_heap[0] = A191113_heap[--A191113_heap_len];
    size_t i = 0;
    while (1) {
        size_t l = (i << 1) + 1;
        size_t r = l + 1;
        size_t smallest = i;
        if (l < A191113_heap_len && A191113_heap[l] < A191113_heap[smallest]) smallest = l;
        if (r < A191113_heap_len && A191113_heap[r] < A191113_heap[smallest]) smallest = r;
        if (smallest == i) break;
        seq_t tmp = A191113_heap[i]; A191113_heap[i] = A191113_heap[smallest]; A191113_heap[smallest] = tmp;
        i = smallest;
    }
    return res;
}

static seq_t A191113_a(idx_t n) {
    if (n == 0) return 0;
    while (A191113_cache_len < (size_t)n) {
        if (A191113_heap_len == 0) A191113_heap_push((seq_t)1);
        seq_t x = A191113_heap_pop();
        if (A191113_cache_len > 0 && x == A191113_cache[A191113_cache_len - 1])
            continue;
        if (A191113_cache_len == A191113_cache_cap) A191113_grow_cache();
        A191113_cache[A191113_cache_len++] = x;
        A191113_heap_push(3 * x - 2);
        A191113_heap_push(4 * x - 2);
    }
    return A191113_cache[n - 1];
}

static seq_t *res_cache = NULL;
static size_t res_cap = 0;
static size_t res_len = 0;
static idx_t src_idx = 0;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (res_len < (size_t)n) {
        src_idx++;
        seq_t x = A191113_a(src_idx);
        if (x % 3 == 1) {
            if (res_len == res_cap) {
                size_t nc = res_cap ? res_cap * 2 : 64;
                seq_t *tmp = mem_resize(seq_t, res_cache, nc);
                if (!tmp) abort();
                res_cache = tmp;
                res_cap = nc;
            }
            res_cache[res_len++] = (x + 2) / 3;
        }
    }
    return res_cache[n - 1];
}
