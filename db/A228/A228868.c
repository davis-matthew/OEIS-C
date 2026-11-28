/*
 * A228868  Sum of all numbers n>=2 such that in their Fermi-Dirac
 *          representation every A050376-factor does not exceed A050376(n).
 * https://oeis.org/A228868
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = -1 + Product_{i=1..n} (A050376(i) + 1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

typedef struct {
    seq_t val;
} A228868_HeapNode;

static A228868_HeapNode *A228868_heap = NULL;
static size_t A228868_heap_size = 0, A228868_heap_cap = 0;
static idx_t A228868_next_prime_candidate = 2;
static seq_t *A228868_cache = NULL;
static size_t A228868_cache_size = 0, A228868_cache_cap = 0;

static void A228868_heap_init(void) {
    A228868_heap_cap = 64;
    A228868_heap = mem_new(A228868_HeapNode, A228868_heap_cap);
    A228868_heap_size = 0;
}

static void A228868_heap_resize(void) {
    A228868_heap_cap *= 2;
    A228868_heap = mem_resize(A228868_HeapNode, A228868_heap, A228868_heap_cap);
}

static void A228868_heap_push(seq_t value) {
    if (!A228868_heap) A228868_heap_init();
    if (A228868_heap_size == A228868_heap_cap) A228868_heap_resize();
    size_t i = A228868_heap_size++;
    A228868_heap[i].val = value;
    while (i > 0) {
        size_t parent = (i - 1) >> 1;
        if (A228868_heap[parent].val <= A228868_heap[i].val) break;
        A228868_HeapNode tmp = A228868_heap[parent];
        A228868_heap[parent] = A228868_heap[i];
        A228868_heap[i] = tmp;
        i = parent;
    }
}

static bool A228868_heap_empty(void) { return A228868_heap_size == 0; }

static seq_t A228868_heap_peek(void) { return A228868_heap[0].val; }

static seq_t A228868_heap_pop(void) {
    seq_t val = A228868_heap[0].val;
    A228868_heap_size--;
    if (A228868_heap_size > 0) {
        A228868_heap[0] = A228868_heap[A228868_heap_size];
        size_t i = 0;
        while (1) {
            size_t left = (i << 1) + 1;
            size_t right = left + 1;
            size_t smallest = i;
            if (left < A228868_heap_size && A228868_heap[left].val < A228868_heap[smallest].val) smallest = left;
            if (right < A228868_heap_size && A228868_heap[right].val < A228868_heap[smallest].val) smallest = right;
            if (smallest == i) break;
            A228868_HeapNode tmp = A228868_heap[i];
            A228868_heap[i] = A228868_heap[smallest];
            A228868_heap[smallest] = tmp;
            i = smallest;
        }
    }
    return val;
}

static void A228868_ensure_cache(size_t n) {
    if (A228868_cache_size >= n) return;
    if (!A228868_cache) {
        A228868_cache_cap = 64;
        A228868_cache = mem_new(seq_t, A228868_cache_cap);
    }
    if (A228868_cache_cap < n) {
        while (A228868_cache_cap < n) A228868_cache_cap *= 2;
        A228868_cache = mem_resize(seq_t, A228868_cache, A228868_cache_cap);
    }

    while (A228868_cache_size < n) {
        while (1) {
            if (A228868_heap_empty()) {
                while (!is_prime(A228868_next_prime_candidate)) ++A228868_next_prime_candidate;
                A228868_heap_push((seq_t)A228868_next_prime_candidate);
                ++A228868_next_prime_candidate;
                continue;
            }
            seq_t heap_min = A228868_heap_peek();
            if ((A228868_next_prime_candidate <= heap_min) &&
                (A228868_next_prime_candidate > 0)) {
                if (is_prime(A228868_next_prime_candidate))
                    A228868_heap_push((seq_t)A228868_next_prime_candidate);
                ++A228868_next_prime_candidate;
                continue;
            }
            break;
        }

        seq_t cur = A228868_heap_pop();
        A228868_cache[A228868_cache_size++] = cur;

        if (cur != 0) {
            seq_t next = cur * cur;
            if (next / cur == cur) {
                A228868_heap_push(next);
            }
        }
    }
}

static seq_t A050376_a(idx_t n) {
    if (n == 0) return 0;
    A228868_ensure_cache((size_t)n);
    return A228868_cache[(size_t)n - 1];
}

seq_t a(idx_t n) {
    seq_t prod = 1;
    for (idx_t i = 1; i <= n; i++) {
        prod = prod * (A050376_a(i) + 1);
    }
    return prod - 1;
}
