/*
 * A153198  Triangle read by rows, T(n,k) = A006789(k) if (n=k) otherwise
 *          zero. = (A006789 * 0^(n-k)).
 * https://oeis.org/A153198
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A006789(k) if n=k else 0, read by rows; a(m) =
 *            A006789(r) if m = r(r+3)/2 (end of row r), else 0
 * Range:     u8 n <= 34, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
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
    /* n = r(r+3)/2  <=>  (2r+3)^2 = 8n+9 */
    uint64_t t = (uint64_t)n * 8u + 9u;
    uint64_t s = 0;
    uint64_t lo = 0, hi = 0xFFFFFFFFull;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= t) lo = mid; else hi = mid - 1;
    }
    s = lo;
    if (s * s != t) return (seq_t)0;
    if (s < 3) return (seq_t)0;
    idx_t r = (idx_t)((s - 3) / 2);
    return A006789_a(r);
}
