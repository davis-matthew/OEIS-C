/*
 * A191178  Integers in (A191127)/3.
 * https://oeis.org/A191178
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m/3 where m runs through the terms of A191127 divisible
 *            by 3 (A191127: closure of 1 under x->3x and x->4x-2); computed
 *            by heap generation
 * Range:     u8 n <= 8, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A178_res = NULL;
static idx_t A178_len = 0;
static size_t A178_cap = 0;

static seq_t *A178_heap = NULL;
static size_t A178_hs = 0;
static size_t A178_hcap = 0;

static bool A178_have_last = false;
static seq_t A178_last = 0;

static void A178_push(seq_t val)
{
    if (A178_hs == A178_hcap) {
        A178_hcap <<= 1;
        A178_heap = mem_resize(seq_t, A178_heap, A178_hcap);
    }
    size_t i = A178_hs++;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A178_heap[p] <= val) break;
        A178_heap[i] = A178_heap[p];
        i = p;
    }
    A178_heap[i] = val;
}

static seq_t A178_pop(void)
{
    seq_t mn = A178_heap[0];
    seq_t last = A178_heap[--A178_hs];
    size_t i = 0;
    while (1) {
        size_t l = (i << 1) + 1;
        if (l >= A178_hs) break;
        size_t r = l + 1;
        size_t s = l;
        if (r < A178_hs && A178_heap[r] < A178_heap[l]) s = r;
        if (A178_heap[s] >= last) break;
        A178_heap[i] = A178_heap[s];
        i = s;
    }
    A178_heap[i] = last;
    return mn;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    if (A178_res == NULL) {
        A178_cap = 64;
        A178_res = mem_new(seq_t, A178_cap);
        A178_hcap = 64;
        A178_heap = mem_new(seq_t, A178_hcap);
        A178_hs = 0;
        A178_push((seq_t)1);
    }

    while (A178_len < n) {
        seq_t cur = A178_pop();
        if (A178_have_last && cur == A178_last) continue;
        A178_have_last = true;
        A178_last = cur;

        if (cur % 3 == 0) {
            if ((size_t)A178_len == A178_cap) {
                A178_cap <<= 1;
                A178_res = mem_resize(seq_t, A178_res, A178_cap);
            }
            A178_res[A178_len++] = cur / 3;
        }

        A178_push((seq_t)3 * cur);
        A178_push((seq_t)4 * cur - (seq_t)2);
    }

    return A178_res[n - 1];
}
