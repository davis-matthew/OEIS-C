/*
 * A153820  Bell number A000110(n) minus Bessel number A006789(n).
 * https://oeis.org/A153820
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000110(n) - A006789(n), Bell number minus Bessel number
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 15, u64 n <= 25, u128 n <= 42,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

/* ---- A000110: Bell numbers via Bell triangle ---- */
static seq_t *A000110_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static seq_t *bell_row = 0;
static seq_t *bell_val = 0;
static size_t bell_cap = 0;
static idx_t bell_top = 0;
static int bell_init = 0;

static void A000110_bell_grow(size_t need)
{
    size_t cap = bell_cap ? bell_cap : 64;
    size_t i;
    seq_t *nr, *nv;
    while (cap < need) cap *= 2;
    nr = A000110_alloc_series(cap);
    nv = A000110_alloc_series(cap);
    for (i = 0; i < bell_cap; i++) {
        nr[i] = bell_row[i];
        nv[i] = bell_val[i];
    }
    bell_row = nr;
    bell_val = nv;
    bell_cap = cap;
}

static seq_t A000110_a(idx_t n)
{
    if (!bell_init) {
        A000110_bell_grow(64);
        bell_row[0] = 1;
        bell_val[0] = 1;
        bell_top = 0;
        bell_init = 1;
    }
    if (n > bell_top && (size_t)n + 2 > bell_cap)
        A000110_bell_grow((size_t)n + 2);
    while (bell_top < n) {
        size_t len = (size_t)bell_top + 1;
        size_t j;
        seq_t above = bell_row[0];
        seq_t tmp = 0;
        bell_row[0] = bell_row[len - 1];
        for (j = 1; j <= len; j++) {
            if (j < len) tmp = bell_row[j];
            bell_row[j] = bell_row[j - 1] + above;
            if (j < len) above = tmp;
        }
        bell_top++;
        bell_val[bell_top] = bell_row[0];
    }
    return bell_val[n];
}

/* ---- A006789: Bessel numbers via weighted Motzkin paths ---- */
static seq_t *A006789_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A006789_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t A006789_a(idx_t n) {
    static seq_t *f = NULL;
    static idx_t fcap = 0;
    static seq_t *v = NULL;
    static idx_t vcap = 0;
    static idx_t done = 0;

    if (f == NULL) {
        fcap = 64;
        f = A006789_alloc_zero(fcap);
        f[0] = 1;
        vcap = 64;
        v = A006789_alloc_zero(vcap);
        v[0] = 1;
        done = 1;
    }

    while (n >= done) {
        idx_t step = done - 1;
        if (step + 3 > fcap) {
            idx_t nc = fcap;
            while (step + 3 > nc) nc *= 2;
            f = A006789_grow_zero(f, fcap, nc);
            fcap = nc;
        }
        seq_t prev = 0;
        for (idx_t h = 0; h <= step + 1; h++) {
            seq_t cur = f[h];
            f[h] = prev + (seq_t)(h + 1) * cur + f[h + 1];
            prev = cur;
        }
        if (done >= vcap) {
            idx_t nc = vcap * 2;
            v = A006789_grow_zero(v, vcap, nc);
            vcap = nc;
        }
        v[done] = f[0];
        done++;
    }

    return v[n];
}

seq_t a(idx_t n)
{
    return A000110_a(n) - A006789_a(n);
}
