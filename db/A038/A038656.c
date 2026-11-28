/*
 * A038656  Gaps of 8 in sequence A038593 (upper terms).
 * https://oeis.org/A038656
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Generate all differences x^3 - y^3 (x > y > 0) in
 *            increasing order by merging, with a min-heap, the streams
 *            (y+k)^3 - y^3 for each gap k. Count how often each difference
 *            occurs and keep those that occur 1, 2 or 3 times (A038593). a(n)
 *            is the n-th such term t whose previous kept term is t - 8
 * Range:     u8 none, u16 n <= 27, u32 n <= 500, u64 n <= 500, u128 n <= 500,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct { uint64_t d, y, k; } A038656_node;

static A038656_node *A038656_heap = NULL;
static size_t A038656_hsz = 0, A038656_hcap = 0;
static uint64_t A038656_nextk = 1;
static bool A038656_have_prev = false;
static uint64_t A038656_prev = 0;
static uint64_t *A038656_res = NULL;
static size_t A038656_rcnt = 0, A038656_rcap = 0;

static uint64_t A038656_val(uint64_t y, uint64_t k)
{
    uint64_t x = y + k;
    return x * x * x - y * y * y;
}

static void A038656_push(uint64_t d, uint64_t y, uint64_t k)
{
    if (A038656_hsz == A038656_hcap) {
        A038656_hcap = A038656_hcap ? A038656_hcap * 2 : 1024;
        A038656_heap = (A038656_node *)realloc(A038656_heap, A038656_hcap * sizeof(A038656_node));
    }
    size_t i = A038656_hsz++;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (A038656_heap[p].d <= d) break;
        A038656_heap[i] = A038656_heap[p];
        i = p;
    }
    A038656_heap[i].d = d; A038656_heap[i].y = y; A038656_heap[i].k = k;
}

static A038656_node A038656_pop(void)
{
    A038656_node top = A038656_heap[0];
    A038656_node last = A038656_heap[--A038656_hsz];
    size_t i = 0, sz = A038656_hsz;
    for (;;) {
        size_t c = 2 * i + 1;
        if (c >= sz) break;
        if (c + 1 < sz && A038656_heap[c + 1].d < A038656_heap[c].d) ++c;
        if (A038656_heap[c].d >= last.d) break;
        A038656_heap[i] = A038656_heap[c];
        i = c;
    }
    if (sz > 0) A038656_heap[i] = last;
    return top;
}

static void A038656_ensure_streams(void)
{
    while (A038656_hsz == 0 ||
           A038656_val(1, A038656_nextk) <= A038656_heap[0].d) {
        A038656_push(A038656_val(1, A038656_nextk), 1, A038656_nextk);
        A038656_nextk++;
    }
}

static void A038656_step(void)
{
    A038656_ensure_streams();
    A038656_node t = A038656_pop();
    uint64_t d = t.d;
    size_t c = 1;
    A038656_push(A038656_val(t.y + 1, t.k), t.y + 1, t.k);
    for (;;) {
        A038656_ensure_streams();
        if (A038656_heap[0].d != d) break;
        A038656_node u = A038656_pop();
        ++c;
        A038656_push(A038656_val(u.y + 1, u.k), u.y + 1, u.k);
    }
    if (c <= 3) {
        if (A038656_have_prev && d - A038656_prev == 8) {
            if (A038656_rcnt == A038656_rcap) {
                A038656_rcap = A038656_rcap ? A038656_rcap * 2 : 256;
                A038656_res = (uint64_t *)realloc(A038656_res, A038656_rcap * sizeof(uint64_t));
            }
            A038656_res[A038656_rcnt++] = d;
        }
        A038656_prev = d;
        A038656_have_prev = true;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A038656_rcnt < (size_t)n) A038656_step();
    return (seq_t)A038656_res[n - 1];
}
