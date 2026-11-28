/*
 * A190848  Integers in (-2+A190806)/3; contains A190806 as a proper
 *          subsequence.
 * https://oeis.org/A190848
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (x_n - 2)/3, where x_n is the n-th term of A190806
 *            (a(1)=1; if x is in A190806 then 2x-1 and 3x+2 are too) that is
 *            congruent to 2 mod 3. A190806 is generated in increasing order
 *            with a min-heap search
 * Range:     u8 n <= 6, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A190848_heap = NULL;
static size_t A190848_cap = 0;
static size_t A190848_sz = 0;

static void A190848_push(seq_t v)
{
    if (A190848_sz >= A190848_cap) {
        size_t nc = A190848_cap < 16 ? 16 : A190848_cap * 2;
        seq_t *t = mem_resize(seq_t, A190848_heap, nc);
        if (!t) return;
        A190848_heap = t;
        A190848_cap = nc;
    }
    size_t i = A190848_sz++;
    A190848_heap[i] = v;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A190848_heap[p] <= A190848_heap[i]) break;
        seq_t t = A190848_heap[p];
        A190848_heap[p] = A190848_heap[i];
        A190848_heap[i] = t;
        i = p;
    }
}

static seq_t A190848_pop(void)
{
    seq_t top = A190848_heap[0];
    seq_t last = A190848_heap[--A190848_sz];
    if (A190848_sz > 0) {
        A190848_heap[0] = last;
        size_t i = 0;
        while (1) {
            size_t l = 2 * i + 1, r = l + 1, s = i;
            if (l < A190848_sz && A190848_heap[l] < A190848_heap[s]) s = l;
            if (r < A190848_sz && A190848_heap[r] < A190848_heap[s]) s = r;
            if (s == i) break;
            seq_t t = A190848_heap[i];
            A190848_heap[i] = A190848_heap[s];
            A190848_heap[s] = t;
            i = s;
        }
    }
    return top;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A190848_heap = NULL;
    A190848_cap = 0;
    A190848_sz = 0;
    A190848_push((seq_t)1);

    seq_t prev = 0;
    bool have_prev = false;
    idx_t count = 0;
    seq_t result = 0;

    while (A190848_sz > 0) {
        seq_t x = A190848_pop();
        if (have_prev && x == prev) continue;
        have_prev = true;
        prev = x;
        if (x % 3 == 2) {
            ++count;
            if (count == n) {
                result = (x - 2) / 3;
                break;
            }
        }
        A190848_push((seq_t)2 * x - (seq_t)1);
        A190848_push((seq_t)3 * x + (seq_t)2);
    }
    mem_free(A190848_heap);
    A190848_heap = NULL;
    A190848_cap = 0;
    A190848_sz = 0;
    return result;
}
