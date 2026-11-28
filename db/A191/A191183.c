/*
 * A191183  Integers in (-1+A191129)/4; contains A191129 as a proper
 *          subsequence.
 * https://oeis.org/A191183
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (b-1)/4 where b runs over the terms of A191129 (1 in A,
 *            3x and 4x+1 in A) that are == 1 (mod 4), excluding b=1; computed
 *            by generating A191129 in order with a min-heap
 * Range:     u8 n <= 19, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191183_heap = NULL;
static size_t A191183_hcap = 0, A191183_hlen = 0;
static seq_t *A191183_out = NULL;
static size_t A191183_ocap = 0, A191183_olen = 0;
static bool A191183_init = false;
static bool A191183_have_last = false;
static seq_t A191183_last = 0;

static void A191183_push(seq_t v) {
    if (A191183_hlen == A191183_hcap) {
        size_t nc = A191183_hcap ? A191183_hcap * 2 : 64;
        A191183_heap = mem_resize(seq_t, A191183_heap, nc);
        A191183_hcap = nc;
    }
    size_t i = A191183_hlen++;
    A191183_heap[i] = v;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A191183_heap[p] <= A191183_heap[i]) break;
        seq_t t = A191183_heap[p]; A191183_heap[p] = A191183_heap[i]; A191183_heap[i] = t;
        i = p;
    }
}

static seq_t A191183_pop(void) {
    seq_t res = A191183_heap[0];
    A191183_heap[0] = A191183_heap[--A191183_hlen];
    size_t i = 0;
    while (1) {
        size_t l = 2 * i + 1, r = l + 1, s = i;
        if (l < A191183_hlen && A191183_heap[l] < A191183_heap[s]) s = l;
        if (r < A191183_hlen && A191183_heap[r] < A191183_heap[s]) s = r;
        if (s == i) break;
        seq_t t = A191183_heap[i]; A191183_heap[i] = A191183_heap[s]; A191183_heap[s] = t;
        i = s;
    }
    return res;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (!A191183_init) {
        A191183_init = true;
        A191183_push((seq_t)1);
    }
    while ((idx_t)A191183_olen < n) {
        seq_t x = A191183_pop();
        if (A191183_have_last && x == A191183_last) continue;
        A191183_have_last = true;
        A191183_last = x;

        seq_t c1 = (seq_t)3 * x;
        if (c1 / 3 == x) A191183_push(c1);
        seq_t c2 = (seq_t)4 * x + 1;
        if ((c2 - 1) / 4 == x) A191183_push(c2);

        if (x > 1 && x % 4 == 1) {
            if (A191183_olen == A191183_ocap) {
                size_t nc = A191183_ocap ? A191183_ocap * 2 : 64;
                A191183_out = mem_resize(seq_t, A191183_out, nc);
                A191183_ocap = nc;
            }
            A191183_out[A191183_olen++] = (x - 1) / 4;
        }
    }
    return A191183_out[(size_t)n - 1];
}
