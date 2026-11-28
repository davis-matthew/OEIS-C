/*
 * A191209  Integers in (A191142)/4; contains A191142 as a proper subsequence.
 * https://oeis.org/A191209
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number x such that 4x is in A191142, where A191142
 *            has a(1)=1 and contains 3x+2 and 4x whenever it contains x;
 *            computed by generating A191142 in order with a min-heap and
 *            keeping the terms divisible by 4, divided by 4
 * Range:     u8 n <= 15, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191209_heap = NULL;
static size_t A191209_hcap = 0, A191209_hlen = 0;
static seq_t *A191209_out = NULL;
static size_t A191209_ocap = 0, A191209_olen = 0;
static bool A191209_init = false;
static bool A191209_have_last = false;
static seq_t A191209_last = 0;

static void A191209_push(seq_t v)
{
    if (A191209_hlen == A191209_hcap) {
        size_t nc = A191209_hcap ? A191209_hcap * 2 : 256;
        A191209_heap = mem_resize(seq_t, A191209_heap, nc);
        A191209_hcap = nc;
    }
    size_t i = A191209_hlen++;
    A191209_heap[i] = v;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A191209_heap[p] <= A191209_heap[i]) break;
        seq_t t = A191209_heap[p]; A191209_heap[p] = A191209_heap[i]; A191209_heap[i] = t;
        i = p;
    }
}

static seq_t A191209_pop(void)
{
    seq_t m = A191209_heap[0];
    A191209_hlen--;
    if (A191209_hlen > 0) {
        A191209_heap[0] = A191209_heap[A191209_hlen];
        size_t i = 0;
        for (;;) {
            size_t l = 2 * i + 1, r = l + 1, s = i;
            if (l < A191209_hlen && A191209_heap[l] < A191209_heap[s]) s = l;
            if (r < A191209_hlen && A191209_heap[r] < A191209_heap[s]) s = r;
            if (s == i) break;
            seq_t t = A191209_heap[i]; A191209_heap[i] = A191209_heap[s]; A191209_heap[s] = t;
            i = s;
        }
    }
    return m;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!A191209_init) {
        A191209_init = true;
        A191209_push((seq_t)1);
    }
    size_t need = (size_t)n;
    while (A191209_olen < need && A191209_hlen > 0) {
        seq_t cur = A191209_pop();
        if (A191209_have_last && cur == A191209_last) continue;
        A191209_have_last = true;
        A191209_last = cur;
        seq_t c4 = cur * (seq_t)4;
        if (c4 / (seq_t)4 == cur) A191209_push(c4);
        seq_t c3 = cur * (seq_t)3 + (seq_t)2;
        if ((c3 - (seq_t)2) / (seq_t)3 == cur && c3 > cur) A191209_push(c3);
        if (cur % (seq_t)4 == 0) {
            if (A191209_olen == A191209_ocap) {
                size_t nc = A191209_ocap ? A191209_ocap * 2 : 256;
                A191209_out = mem_resize(seq_t, A191209_out, nc);
                A191209_ocap = nc;
            }
            A191209_out[A191209_olen++] = cur / (seq_t)4;
        }
    }
    if (A191209_olen < need) return (seq_t)0;
    return A191209_out[need - 1];
}
