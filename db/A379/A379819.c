/*
 * A379819  Irregular triangle T(n, k), n >= 0, k >= 0, read by rows such that
 *          T(n,k) = f(n,k)/f(2^k-1,k) where f(n,k) is defined in Comments.
 * https://oeis.org/A379819
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, tabf
 * Formula:   T(n,k) = c(n,wt(n)-k), wt = A000120; c(2n+1,k) = c(n,k) +
 *            (wt(n)-k+2)*c(n,k-1), c(2n,k) = (wt(n)-k+1)*c(2n+1,k) + c(n,k-1)
 *            for n>0,k>0; c(n,0)=A341392(n), c(0,0)=1. a(n) is T read by rows
 *            (row r has wt(r)+1 entries)
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static unsigned A379819_wt(idx_t x)
{
    unsigned c = 0;
    while (x) { c++; x &= x - 1; }
    return c;
}

/* fills out[0..wt(n)] with c(n,k) */
static void A379819_cvec(idx_t n, seq_t *out)
{
    if (n == 0) { out[0] = (seq_t)1; return; }
    idx_t m = n >> 1;
    unsigned w = A379819_wt(m);
    seq_t *t = mem_new(seq_t, w + 3);
    seq_t *o = mem_new(seq_t, w + 3);
    A379819_cvec(m, t);
    for (unsigned k = 0; k <= w + 1; k++) {
        seq_t v = (k <= w) ? t[k] : (seq_t)0;
        if (k >= 1) v += (seq_t)(w - k + 2) * t[k - 1];
        o[k] = v;
    }
    if (n & 1) {
        for (unsigned k = 0; k <= w + 1; k++) out[k] = o[k];
    } else {
        out[0] = (seq_t)(1 + w) * t[0];
        for (unsigned k = 1; k <= w; k++)
            out[k] = (seq_t)(w - k + 1) * o[k] + t[k - 1];
    }
    mem_free(t);
    mem_free(o);
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t rem = n;
    for (;;) {
        idx_t len = (idx_t)A379819_wt(r) + 1;
        if (rem < len) break;
        rem -= len;
        r++;
    }
    unsigned w = A379819_wt(r);
    seq_t *v = mem_new(seq_t, w + 2);
    A379819_cvec(r, v);
    seq_t res = v[w - (unsigned)rem];
    mem_free(v);
    return res;
}
