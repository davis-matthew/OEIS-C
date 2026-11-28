/*
 * A038654  Gaps of 7 in sequence A038593 (upper terms).
 * https://oeis.org/A038654
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Generate the differences x^3 - y^3 (x > y > 0) in
 *            increasing order with a heap of streams, one per k = x - y. Keep
 *            the values that have at most 3 representations (these are the
 *            terms of A038593). a(n) is the n-th kept value d for which the
 *            kept value just before it is d - 7
 * Range:     u8 n <= 3, u16 n <= 69, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* heap of streams: value = (b+k)^3 - b^3 */
static seq_t *A038654_hv = NULL;
static uint64_t *A038654_hk = NULL;
static uint64_t *A038654_hb = NULL;
static size_t A038654_hn = 0, A038654_hcap = 0;

static uint64_t A038654_nextk = 1;
static seq_t A038654_nkval = 7;   /* value of stream k=nextk at b=1 */

static seq_t *A038654_res = NULL;
static size_t A038654_rn = 0, A038654_rcap = 0;
static bool A038654_have_prev = false;
static seq_t A038654_prev = 0;

static seq_t A038654_cd(uint64_t k, uint64_t b)
{
    seq_t K = (seq_t)k, B = (seq_t)b;
    return K * ((seq_t)3 * B * B + (seq_t)3 * K * B + K * K);
}

static void A038654_swap(size_t i, size_t j)
{
    seq_t tv = A038654_hv[i]; A038654_hv[i] = A038654_hv[j]; A038654_hv[j] = tv;
    uint64_t t = A038654_hk[i]; A038654_hk[i] = A038654_hk[j]; A038654_hk[j] = t;
    t = A038654_hb[i]; A038654_hb[i] = A038654_hb[j]; A038654_hb[j] = t;
}

static void A038654_push(seq_t v, uint64_t k, uint64_t b)
{
    if (A038654_hn == A038654_hcap) {
        size_t nc = A038654_hcap ? A038654_hcap * 2 : 64;
        if (A038654_hv) A038654_hv = mem_resize(seq_t, A038654_hv, nc);
        else A038654_hv = mem_new(seq_t, nc);
        if (A038654_hk) A038654_hk = mem_resize(uint64_t, A038654_hk, nc);
        else A038654_hk = mem_new(uint64_t, nc);
        if (A038654_hb) A038654_hb = mem_resize(uint64_t, A038654_hb, nc);
        else A038654_hb = mem_new(uint64_t, nc);
        A038654_hcap = nc;
    }
    size_t i = A038654_hn++;
    A038654_hv[i] = v; A038654_hk[i] = k; A038654_hb[i] = b;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (A038654_hv[i] < A038654_hv[p]) { A038654_swap(i, p); i = p; }
        else break;
    }
}

static void A038654_siftdown(size_t i)
{
    for (;;) {
        size_t l = 2 * i + 1, r = l + 1, m = i;
        if (l < A038654_hn && A038654_hv[l] < A038654_hv[m]) m = l;
        if (r < A038654_hn && A038654_hv[r] < A038654_hv[m]) m = r;
        if (m == i) break;
        A038654_swap(i, m);
        i = m;
    }
}

static void A038654_ensure(void)
{
    while (A038654_hn == 0 || A038654_nkval <= A038654_hv[0]) {
        A038654_push(A038654_nkval, A038654_nextk, 1);
        A038654_nextk++;
        A038654_nkval = A038654_cd(A038654_nextk, 1);
    }
}

static void A038654_next_distinct(seq_t *val, size_t *cnt)
{
    A038654_ensure();
    seq_t v = A038654_hv[0];
    size_t c = 0;
    for (;;) {
        A038654_ensure();
        if (A038654_hv[0] != v) break;
        c++;
        uint64_t k = A038654_hk[0], b = A038654_hb[0] + 1;
        A038654_hb[0] = b;
        A038654_hv[0] = A038654_cd(k, b);
        A038654_siftdown(0);
    }
    *val = v;
    *cnt = c;
}

static void A038654_append(seq_t d)
{
    if (A038654_rn == A038654_rcap) {
        size_t nc = A038654_rcap ? A038654_rcap * 2 : 256;
        if (A038654_res) A038654_res = mem_resize(seq_t, A038654_res, nc);
        else A038654_res = mem_new(seq_t, nc);
        A038654_rcap = nc;
    }
    A038654_res[A038654_rn++] = d;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while ((idx_t)A038654_rn < n) {
        seq_t d;
        size_t c;
        A038654_next_distinct(&d, &c);
        if (c <= 3) {
            if (A038654_have_prev && d == A038654_prev + 7) A038654_append(d);
            A038654_prev = d;
            A038654_have_prev = true;
        }
    }
    return A038654_res[(size_t)(n - 1)];
}
