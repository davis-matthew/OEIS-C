/*
 * A153197  Binomial transform of Bessel numbers A006789.
 * https://oeis.org/A153197
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*A006789(k), A006789 = 1, 1, 2,
 *            5, 14, 43, ... (offset 0)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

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

seq_t a(idx_t n) {
    seq_t *row = mem_new(seq_t, (size_t)(n + 1));
    row[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        for (idx_t j = i; j >= 1; j--) {
            row[j] = row[j] + row[j - 1];
        }
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= n; k++) {
        sum += row[k] * A006789_a(k);
    }
    mem_free(row);
    return sum;
}
