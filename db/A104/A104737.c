/*
 * A104737  Positions of records in A104705.
 * https://oeis.org/A104737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th left-to-right maximum (record) of
 *            A104705, found by simulating A104705 (treap-based list
 *            rearrangement)
 * Range:     u8 n <= 44, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

struct R4Node {
    uint64_t val;
    uint32_t prio;
    struct R4Node *l, *r;
    size_t sz;
};

static size_t r4_sz(struct R4Node *t) { return t ? t->sz : 0; }
static void r4_upd(struct R4Node *t) { if (t) t->sz = 1 + r4_sz(t->l) + r4_sz(t->r); }

static uint32_t r4_rng = 2463534242u;
static uint32_t r4_rand(void) { r4_rng = r4_rng * 1664525u + 1013904223u; return r4_rng; }

static struct R4Node *r4_new(uint64_t v)
{
    struct R4Node *n = (struct R4Node *)malloc(sizeof *n);
    n->val = v; n->prio = r4_rand(); n->l = n->r = NULL; n->sz = 1;
    return n;
}

static struct R4Node *r4_merge(struct R4Node *a, struct R4Node *b)
{
    if (!a) return b;
    if (!b) return a;
    if (a->prio < b->prio) { a->r = r4_merge(a->r, b); r4_upd(a); return a; }
    b->l = r4_merge(a, b->l); r4_upd(b); return b;
}

static void r4_split(struct R4Node *t, size_t k, struct R4Node **l, struct R4Node **r)
{
    if (!t) { *l = *r = NULL; return; }
    if (r4_sz(t->l) >= k) {
        r4_split(t->l, k, l, &t->l);
        *r = t; r4_upd(t);
    } else {
        r4_split(t->r, k - r4_sz(t->l) - 1, &t->r, r);
        *l = t; r4_upd(t);
    }
}

static struct R4Node *r4_build(uint64_t lo, uint64_t hi)
{
    if (lo > hi) return NULL;
    uint64_t mid = (lo + hi) >> 1;
    struct R4Node *node = r4_new(mid);
    node->l = r4_build(lo, mid - 1);
    node->r = r4_build(mid + 1, hi);
    r4_upd(node);
    return node;
}

#define R4_PLIM 5000000UL
static uint32_t *r4_primes = NULL;

static void r4_init_primes(void)
{
    if (r4_primes) return;
    size_t limit = R4_PLIM;
    bool *comp = (bool *)malloc(limit + 1);
    memset(comp, 0, limit + 1);
    for (size_t i = 2; i * i <= limit; ++i)
        if (!comp[i])
            for (size_t j = i * i; j <= limit; j += i) comp[j] = 1;
    size_t cnt = 0;
    for (size_t i = 2; i <= limit; ++i) if (!comp[i]) ++cnt;
    r4_primes = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    size_t idx = 0;
    for (size_t i = 2; i <= limit; ++i) if (!comp[i]) r4_primes[idx++] = (uint32_t)i;
    free(comp);
}

static struct R4Node *r4_root = NULL;
static uint64_t r4_next = 2;
static bool r4_inited = false;

static uint64_t r4_step(void)
{
    struct R4Node *first, *rest;
    r4_split(r4_root, 1, &first, &rest);
    uint64_t val = first->val;
    size_t pos = r4_primes[val - 1];
    while (pos > r4_sz(rest)) {
        size_t need = pos + 1 - r4_sz(rest);
        struct R4Node *extra = r4_build(r4_next, r4_next + need - 1);
        r4_next += need;
        rest = r4_merge(rest, extra);
    }
    struct R4Node *left, *right;
    r4_split(rest, pos, &left, &right);
    first->l = first->r = NULL;
    r4_upd(first);
    r4_root = r4_merge(r4_merge(left, first), right);
    return val;
}

static uint64_t *r4_rec = NULL;
static size_t r4_rec_len = 0, r4_rec_cap = 0;
static uint64_t r4_idx = 0, r4_max = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!r4_inited) {
        r4_init_primes();
        r4_root = r4_new(1);
        r4_inited = true;
    }
    while (r4_rec_len < (size_t)n) {
        uint64_t v = r4_step();
        ++r4_idx;
        if (v > r4_max) {
            r4_max = v;
            if (r4_rec_len == r4_rec_cap) {
                r4_rec_cap = r4_rec_cap ? r4_rec_cap * 2 : 64;
                r4_rec = (uint64_t *)realloc(r4_rec, r4_rec_cap * sizeof(uint64_t));
            }
            r4_rec[r4_rec_len++] = r4_idx;
        }
    }
    return (seq_t)r4_rec[n - 1];
}
