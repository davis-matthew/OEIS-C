/*
 * A137912  Greatest of at least two consecutive numbers whose product is
 *          A045619(n).
 * https://oeis.org/A137912
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; for n>1, a(n) = greatest factor of the longest run of
 *            >=2 consecutive integers whose product is A045619(n) (A045619
 *            searched with a min-heap)
 * Range:     u8 n <= 4, u16 n <= 66, u32 n <= 2219, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef struct {
    seq_t prod;
    idx_t k;
    idx_t l;
} A137912_Node;

typedef struct {
    A137912_Node *data;
    size_t size;
    size_t cap;
} A137912_Heap;

static void A137912_push(A137912_Heap *h, A137912_Node node) {
    if (h->size == h->cap) {
        A137912_Node *nd;
        size_t i2;
        h->cap *= 2;
        nd = mem_new(A137912_Node, h->cap);
        for (i2 = 0; i2 < h->size; i2++) nd[i2] = h->data[i2];
        mem_free(h->data);
        h->data = nd;
    }
    size_t i = h->size++;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (h->data[p].prod <= node.prod) break;
        h->data[i] = h->data[p];
        i = p;
    }
    h->data[i] = node;
}

static A137912_Node A137912_pop(A137912_Heap *h) {
    A137912_Node ret = h->data[0];
    A137912_Node last = h->data[--h->size];
    size_t i = 0;
    while (true) {
        size_t l = 2 * i + 1;
        if (l >= h->size) break;
        size_t r = l + 1;
        size_t j = (r < h->size && h->data[r].prod < h->data[l].prod) ? r : l;
        if (last.prod <= h->data[j].prod) break;
        h->data[i] = h->data[j];
        i = j;
    }
    h->data[i] = last;
    return ret;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    idx_t need = n - 1;
    size_t init_cap = (size_t)need * 2 + 10;

    A137912_Heap h;
    h.data = mem_new(A137912_Node, init_cap * 2);
    h.size = 0;
    h.cap = init_cap * 2;

    for (idx_t k = 1; k <= (idx_t)init_cap; ++k) {
        A137912_Node nd;
        nd.prod = (seq_t)k * ((seq_t)k + 1);
        nd.k = k;
        nd.l = 2;
        A137912_push(&h, nd);
    }

    seq_t last = 0;
    bool last_set = false;
    idx_t count = 0;
    idx_t best = 0;

    while (true) {
        A137912_Node cur = A137912_pop(&h);
        idx_t end = cur.k + cur.l - 1;
        if (!last_set || cur.prod != last) {
            if (count == need) break;
            last = cur.prod;
            last_set = true;
            ++count;
            best = end;
        } else {
            if (end < best) best = end;
        }
        A137912_Node nxt;
        nxt.k = cur.k;
        nxt.l = cur.l + 1;
        nxt.prod = cur.prod * ((seq_t)(cur.k + cur.l));
        A137912_push(&h, nxt);
    }

    mem_free(h.data);
    return (seq_t)best;
}
