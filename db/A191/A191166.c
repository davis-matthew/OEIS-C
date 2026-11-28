/*
 * A191166  Integers in (1+A191121)/3; contains A191121 as a proper
 *          subsequence.
 * https://oeis.org/A191166
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1+b(k))/3 where b = A191121 (closure of 1 under x->3x-1,
 *            x->4x-1, sorted) and b(k) runs over its terms congruent to 2 mod
 *            3; computed by a min-heap generation
 * Range:     u8 n <= 25, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191166_heap = NULL;
static size_t A191166_hlen = 0, A191166_hcap = 0;
static seq_t *A191166_res = NULL;
static size_t A191166_rlen = 0, A191166_rcap = 0;
static bool A191166_started = false;
static seq_t A191166_last = 0;

static void A191166_push(seq_t v)
{
    if (A191166_hlen >= A191166_hcap) {
        A191166_hcap = A191166_hcap ? A191166_hcap * 2 : 64;
        A191166_heap = mem_resize(seq_t, A191166_heap, A191166_hcap);
    }
    size_t i = A191166_hlen++;
    A191166_heap[i] = v;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (A191166_heap[i] < A191166_heap[p]) {
            seq_t t = A191166_heap[i]; A191166_heap[i] = A191166_heap[p]; A191166_heap[p] = t;
            i = p;
        } else break;
    }
}

static seq_t A191166_pop(void)
{
    seq_t root = A191166_heap[0];
    A191166_hlen--;
    if (A191166_hlen > 0) {
        A191166_heap[0] = A191166_heap[A191166_hlen];
        size_t i = 0;
        while (1) {
            size_t l = 2 * i + 1, r = l + 1;
            if (l >= A191166_hlen) break;
            size_t m = l;
            if (r < A191166_hlen && A191166_heap[r] < A191166_heap[l]) m = r;
            if (A191166_heap[m] < A191166_heap[i]) {
                seq_t t = A191166_heap[i]; A191166_heap[i] = A191166_heap[m]; A191166_heap[m] = t;
                i = m;
            } else break;
        }
    }
    return root;
}

seq_t a(idx_t n)
{
    if (!A191166_started) {
        A191166_started = true;
        A191166_push((seq_t)1);
        A191166_last = 0;
    }
    while (A191166_rlen < (size_t)n) {
        if (A191166_hlen == 0) break;
        seq_t x = A191166_pop();
        if (x == A191166_last) continue;
        A191166_last = x;

        seq_t c1 = (seq_t)3 * x - (seq_t)1;
        if ((c1 + (seq_t)1) / (seq_t)3 == x && c1 > x) A191166_push(c1);
        seq_t c2 = (seq_t)4 * x - (seq_t)1;
        if ((c2 + (seq_t)1) / (seq_t)4 == x && c2 > x) A191166_push(c2);

        if (x % (seq_t)3 == (seq_t)2) {
            if (A191166_rlen >= A191166_rcap) {
                A191166_rcap = A191166_rcap ? A191166_rcap * 2 : 64;
                A191166_res = mem_resize(seq_t, A191166_res, A191166_rcap);
            }
            A191166_res[A191166_rlen++] = (x + (seq_t)1) / (seq_t)3;
        }
    }
    return A191166_res[(size_t)n - 1];
}
