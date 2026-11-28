/*
 * A191158  Integers in (-2+A191117)/4; contains A191117 as a proper
 *          subsequence.
 * https://oeis.org/A191158
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   union of A191117 and the integers (x-2)/4 for x in A191117;
 *            computed by merging the two sorted streams
 * Range:     u8 n <= 4, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

typedef struct {
    seq_t *data;
    size_t size;
    size_t cap;
} A191158_heap_t;

static A191158_heap_t A191158_heap = {NULL, 0, 0};
static seq_t *A191158_terms = NULL;
static size_t A191158_tcap = 0, A191158_tlen = 0;
static int A191158_init = 0;

static void A191158_push(seq_t val) {
    A191158_heap_t *h = &A191158_heap;
    if (h->size == h->cap) {
        size_t nc = h->cap ? h->cap * 2 : 16;
        h->data = mem_resize(seq_t, h->data, nc);
        h->cap = nc;
    }
    h->data[h->size++] = val;
    size_t i = h->size - 1;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (h->data[p] <= h->data[i]) break;
        seq_t t = h->data[i];
        h->data[i] = h->data[p];
        h->data[p] = t;
        i = p;
    }
}

static seq_t A191158_pop(void) {
    A191158_heap_t *h = &A191158_heap;
    seq_t top = h->data[0];
    h->size--;
    if (h->size > 0) {
        h->data[0] = h->data[h->size];
        size_t i = 0;
        while (1) {
            size_t l = 2 * i + 1, r = l + 1;
            if (l >= h->size) break;
            size_t s = l;
            if (r < h->size && h->data[r] < h->data[l]) s = r;
            if (h->data[i] <= h->data[s]) break;
            seq_t t = h->data[i];
            h->data[i] = h->data[s];
            h->data[s] = t;
            i = s;
        }
    }
    return top;
}

/* ensure at least m terms of A191117 (0-indexed access afterwards) */
static void A191158_ensure(size_t m) {
    if (!A191158_init) {
        A191158_push(1);
        A191158_init = 1;
    }
    while (A191158_tlen < m) {
        seq_t x = A191158_pop();
        if (A191158_tlen == 0 || x != A191158_terms[A191158_tlen - 1]) {
            if (A191158_tlen == A191158_tcap) {
                size_t nc = A191158_tcap ? A191158_tcap * 2 : 16;
                A191158_terms = mem_resize(seq_t, A191158_terms, nc);
                A191158_tcap = nc;
            }
            A191158_terms[A191158_tlen++] = x;
            A191158_push(3 * x - 2);
            A191158_push(4 * x + 2);
        }
    }
}

seq_t a(idx_t n) {
    static seq_t *U = NULL;
    static size_t ulen = 0, ucap = 0;
    static size_t ia = 0, jd = 0;

    while (ulen < (size_t)n) {
        A191158_ensure(ia + 1);
        /* advance derived pointer to next term congruent to 2 mod 4 */
        while (1) {
            A191158_ensure(jd + 1);
            if (A191158_terms[jd] % 4 == 2) break;
            jd++;
        }
        seq_t av = A191158_terms[ia];
        seq_t dv = (A191158_terms[jd] - 2) / 4;
        seq_t out;
        if (dv < av) {
            out = dv;
            jd++;
        } else if (av < dv) {
            out = av;
            ia++;
        } else {
            out = av;
            ia++;
            jd++;
        }
        if (ulen == ucap) {
            size_t nc = ucap ? ucap * 2 : 16;
            U = mem_resize(seq_t, U, nc);
            ucap = nc;
        }
        U[ulen++] = out;
    }
    return U[n - 1];
}
