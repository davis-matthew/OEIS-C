/*
 * A191168  Integers in (1+A191122)/3; contains A191122 as a proper
 *          subsequence.
 * https://oeis.org/A191168
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1+x)/3 for the n-th term x of A191122 (a(1)=1, x in A =>
 *            3x-1, 4x in A) with x == 2 (mod 3); computed by a heap-driven
 *            generation of A191122 and filtering
 * Range:     u8 n <= 30, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191168_heap = NULL;
static size_t A191168_hsize = 0, A191168_hcap = 0;

static void A191168_heap_push(seq_t v) {
    if (A191168_hsize == A191168_hcap) {
        size_t nc = A191168_hcap ? A191168_hcap << 1 : 64;
        seq_t *p = mem_resize(seq_t, A191168_heap, nc);
        if (!p) abort();
        A191168_heap = p;
        A191168_hcap = nc;
    }
    size_t i = A191168_hsize++;
    A191168_heap[i] = v;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A191168_heap[p] <= A191168_heap[i]) break;
        seq_t t = A191168_heap[p]; A191168_heap[p] = A191168_heap[i]; A191168_heap[i] = t;
        i = p;
    }
}

static seq_t A191168_heap_pop(void) {
    seq_t ret = A191168_heap[0];
    A191168_heap[0] = A191168_heap[--A191168_hsize];
    size_t i = 0;
    for (;;) {
        size_t l = (i << 1) + 1, r = l + 1, s = i;
        if (l < A191168_hsize && A191168_heap[l] < A191168_heap[s]) s = l;
        if (r < A191168_hsize && A191168_heap[r] < A191168_heap[s]) s = r;
        if (s == i) break;
        seq_t t = A191168_heap[i]; A191168_heap[i] = A191168_heap[s]; A191168_heap[s] = t;
        i = s;
    }
    return ret;
}

/* hash set, values are >= 1 so 0 marks an empty slot */
static seq_t *A191168_keys = NULL;
static size_t A191168_hmask = 0;

static size_t A191168_hash(seq_t v) {
    uint64_t x = (uint64_t)(v & (seq_t)0xFFFFFFFFu) ^ ((uint64_t)((v >> 32) & (seq_t)0xFFFFFFFFu) << 32);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return (size_t)x;
}

static bool A191168_insert(seq_t v) {
    if (!A191168_keys) {
        size_t cap = (size_t)1 << 18;
        A191168_hmask = cap - 1;
        A191168_keys = mem_new(seq_t, cap);
        if (!A191168_keys) abort();
    }
    size_t h = A191168_hash(v) & A191168_hmask;
    for (;;) {
        if (A191168_keys[h] == 0) { A191168_keys[h] = v; return true; }
        if (A191168_keys[h] == v) return false;
        h = (h + 1) & A191168_hmask;
    }
}

static seq_t *A191168_cache = NULL;
static size_t A191168_len = 0, A191168_cap = 0;
static bool A191168_started = false;

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (!A191168_started) {
        A191168_started = true;
        A191168_insert((seq_t)1);
        A191168_heap_push((seq_t)1);
    }
    while ((idx_t)A191168_len < n) {
        seq_t x = A191168_heap_pop();
        seq_t c1 = (seq_t)3 * x - (seq_t)1;
        seq_t c2 = (seq_t)4 * x;
        if ((c1 + (seq_t)1) / (seq_t)3 == x && A191168_insert(c1)) A191168_heap_push(c1);
        if (c2 / (seq_t)4 == x && A191168_insert(c2)) A191168_heap_push(c2);
        if (x % (seq_t)3 == (seq_t)2) {
            if (A191168_len == A191168_cap) {
                size_t nc = A191168_cap ? A191168_cap << 1 : 64;
                seq_t *p = mem_resize(seq_t, A191168_cache, nc);
                if (!p) abort();
                A191168_cache = p;
                A191168_cap = nc;
            }
            A191168_cache[A191168_len++] = (x + (seq_t)1) / (seq_t)3;
        }
    }
    return A191168_cache[n - 1];
}
