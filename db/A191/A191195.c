/*
 * A191195  Integers in (A191135)/4; contains A191135 as a proper subsequence.
 * https://oeis.org/A191195
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   terms of A191135 (a(1)=1; x in a => 3x+1, 4x in a) that are
 *            divisible by 4, divided by 4; computed by min-heap generation in
 *            ascending order
 * Range:     u8 n <= 9, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191195_heap = NULL;
static size_t A191195_hcap = 0, A191195_hlen = 0;
static seq_t *A191195_res = NULL;
static size_t A191195_rcap = 0, A191195_rlen = 0;
static bool A191195_init = false;
static bool A191195_have_last = false;
static seq_t A191195_last = 0;

static void A191195_push(seq_t v) {
    if (A191195_hlen + 1 > A191195_hcap) {
        size_t nc = A191195_hcap ? A191195_hcap * 2 : 64;
        A191195_heap = mem_resize(seq_t, A191195_heap, nc);
        A191195_hcap = nc;
    }
    size_t i = A191195_hlen++;
    A191195_heap[i] = v;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (A191195_heap[p] <= A191195_heap[i]) break;
        seq_t t = A191195_heap[p]; A191195_heap[p] = A191195_heap[i]; A191195_heap[i] = t;
        i = p;
    }
}

static seq_t A191195_pop(void) {
    seq_t root = A191195_heap[0];
    A191195_heap[0] = A191195_heap[--A191195_hlen];
    size_t i = 0;
    for (;;) {
        size_t l = 2 * i + 1, r = l + 1, m = i;
        if (l < A191195_hlen && A191195_heap[l] < A191195_heap[m]) m = l;
        if (r < A191195_hlen && A191195_heap[r] < A191195_heap[m]) m = r;
        if (m == i) break;
        seq_t t = A191195_heap[m]; A191195_heap[m] = A191195_heap[i]; A191195_heap[i] = t;
        i = m;
    }
    return root;
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (!A191195_init) {
        A191195_init = true;
        A191195_push((seq_t)1);
    }
    while (A191195_rlen < (size_t)n && A191195_hlen > 0) {
        seq_t x = A191195_pop();
        if (A191195_have_last && x == A191195_last) continue;
        A191195_have_last = true;
        A191195_last = x;

        seq_t y1 = x * (seq_t)4;
        if (y1 / (seq_t)4 == x) A191195_push(y1);
        seq_t y2 = x * (seq_t)3 + (seq_t)1;
        if ((y2 - (seq_t)1) / (seq_t)3 == x && y2 > x) A191195_push(y2);

        if (x % (seq_t)4 == 0) {
            if (A191195_rlen + 1 > A191195_rcap) {
                size_t nc = A191195_rcap ? A191195_rcap * 2 : 64;
                A191195_res = mem_resize(seq_t, A191195_res, nc);
                A191195_rcap = nc;
            }
            A191195_res[A191195_rlen++] = x / (seq_t)4;
        }
    }
    if ((size_t)n > A191195_rlen) return (seq_t)0;
    return A191195_res[(size_t)n - 1];
}
