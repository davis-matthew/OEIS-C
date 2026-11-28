/*
 * A330681  a(n) = A283980(A025487(n)).
 * https://oeis.org/A330681
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A283980(A025487(n)); A025487(n) is found by a min-heap
 *            search over nonincreasing exponent vectors, then
 *            2^e1*3^e2*5^e3*... maps to 6^e1*5^e2*7^e3*
 * Range:     u8 n <= 6, u16 n <= 17, u32 n <= 79, u64 n <= 638,
 *            u128 n <= 12868, big any n
 * Validated: full, pass, 15703 terms through n = 15703 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A330681_MAXLEN 26

static const unsigned A330681_pr[30] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113
};

typedef struct {
    seq_t *val;
    uint8_t *ex;     /* A330681_MAXLEN bytes per node */
    uint8_t *len;
    size_t *heap;
    size_t cnt, cap, hn, hcap;
} A330681_state;

static bool A330681_less(const A330681_state *s, size_t x, size_t y) {
    return s->val[x] < s->val[y];
}

static void A330681_push(A330681_state *s, size_t id) {
    if (s->hn == s->hcap) {
        s->hcap *= 2;
        s->heap = mem_resize(size_t, s->heap, s->hcap);
    }
    size_t i = s->hn++;
    s->heap[i] = id;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (A330681_less(s, s->heap[i], s->heap[p])) {
            size_t t = s->heap[i]; s->heap[i] = s->heap[p]; s->heap[p] = t;
            i = p;
        } else break;
    }
}

static size_t A330681_pop(A330681_state *s) {
    size_t top = s->heap[0];
    s->hn--;
    if (s->hn > 0) {
        s->heap[0] = s->heap[s->hn];
        size_t i = 0;
        for (;;) {
            size_t l = 2 * i + 1, r = l + 1, m = i;
            if (l < s->hn && A330681_less(s, s->heap[l], s->heap[m])) m = l;
            if (r < s->hn && A330681_less(s, s->heap[r], s->heap[m])) m = r;
            if (m == i) break;
            size_t t = s->heap[i]; s->heap[i] = s->heap[m]; s->heap[m] = t;
            i = m;
        }
    }
    return top;
}

static void A330681_add(A330681_state *s, size_t parent, bool append) {
    unsigned L = s->len[parent];
    unsigned idx;
    {
        const uint8_t *pe0 = s->ex + parent * A330681_MAXLEN;
        if (append) {
            if (L >= A330681_MAXLEN) return;
            idx = L;
        } else {
            if (L == 0) return;
            if (L > 1 && !(pe0[L - 2] > pe0[L - 1])) return;
            idx = L - 1;
        }
    }
    seq_t p = (seq_t)A330681_pr[idx];
    seq_t child = s->val[parent] * p;
    if (child / p != s->val[parent]) return;  /* overflow in native type */
    if (s->cnt == s->cap) {
        s->cap *= 2;
        s->val = mem_resize(seq_t, s->val, s->cap);
        s->ex = mem_resize(uint8_t, s->ex, s->cap * A330681_MAXLEN);
        s->len = mem_resize(uint8_t, s->len, s->cap);
    }
    /* take pointers only after any reallocation */
    const uint8_t *pe = s->ex + parent * A330681_MAXLEN;
    size_t id = s->cnt++;
    uint8_t *ce = s->ex + id * A330681_MAXLEN;
    for (unsigned k = 0; k < A330681_MAXLEN; ++k) ce[k] = pe[k];
    if (append) { ce[L] = 1; s->len[id] = (uint8_t)(L + 1); }
    else { ce[L - 1] = (uint8_t)(ce[L - 1] + 1); s->len[id] = (uint8_t)L; }
    s->val[id] = child;
    A330681_push(s, id);
}

seq_t a(idx_t n) {
    A330681_state s;
    s.cap = 1024; s.hcap = 1024; s.cnt = 0; s.hn = 0;
    s.val = mem_new(seq_t, s.cap);
    s.ex = mem_new(uint8_t, s.cap * A330681_MAXLEN);
    s.len = mem_new(uint8_t, s.cap);
    s.heap = mem_new(size_t, s.hcap);

    s.val[0] = 1; s.len[0] = 0;
    s.cnt = 1;
    A330681_push(&s, 0);

    size_t cur = 0;
    for (idx_t k = 0; k < n; ++k) {
        cur = A330681_pop(&s);
        A330681_add(&s, cur, true);
        A330681_add(&s, cur, false);
    }

    seq_t res = 1;
    unsigned L = s.len[cur];
    const uint8_t *e = s.ex + cur * A330681_MAXLEN;
    for (unsigned i = 0; i < L; ++i) {
        seq_t base = (i == 0) ? (seq_t)6 : (seq_t)A330681_pr[i + 1];
        for (unsigned j = 0; j < e[i]; ++j) res *= base;
    }

    mem_free(s.val);
    mem_free(s.ex);
    mem_free(s.len);
    mem_free(s.heap);
    return res;
}
