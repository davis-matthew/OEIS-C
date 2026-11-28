/*
 * A064073  Generalized tangent number d(8,n).
 * https://oeis.org/A064073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2^(4n-1) * A000464(n-1), where A000464 has e.g.f.
 *            sin(x)/cos(2x)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 4, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: full, pass, 177 terms through n = 177 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A000464_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A000464_pc = NULL;
static seq_t *A000464_pd = NULL;
static seq_t *A000464_vals = NULL;
static idx_t A000464_cap = 0;
static idx_t A000464_vcap = 0;
static idx_t A000464_mcur = 0;
static int A000464_inited = 0;

static void A000464_ensure_cap(idx_t need)
{
    idx_t newcap, i, nv;
    seq_t *c2, *d2, *v2;
    if (need <= A000464_cap) return;
    newcap = 2 * need;
    if (newcap < 64) newcap = 64;
    nv = newcap / 2 + 2;
    c2 = A000464_alloc_zero(newcap);
    d2 = A000464_alloc_zero(newcap);
    v2 = A000464_alloc_zero(nv);
    if (A000464_inited) {
        for (i = 0; i <= A000464_mcur && i < A000464_cap; i++) c2[i] = A000464_pc[i];
        for (i = 0; i < A000464_vcap; i++) v2[i] = A000464_vals[i];
    }
    A000464_pc = c2;
    A000464_pd = d2;
    A000464_vals = v2;
    A000464_cap = newcap;
    A000464_vcap = nv;
}

static seq_t A000464_a(idx_t n)
{
    idx_t target = 2 * n + 1;
    idx_t i;
    A000464_ensure_cap(target + 4);
    if (!A000464_inited) {
        A000464_pc[0] = 1;
        A000464_mcur = 0;
        A000464_inited = 1;
    }
    while (A000464_mcur < target) {
        idx_t m = A000464_mcur;
        seq_t *tmp;
        for (i = 0; i <= m + 1; i++) {
            seq_t v = A000464_pc[i + 1] * (seq_t)(i + 1);
            if (i > 0) v += A000464_pc[i - 1] * (seq_t)i;
            A000464_pd[i] = v;
        }
        tmp = A000464_pc;
        A000464_pc = A000464_pd;
        A000464_pd = tmp;
        A000464_mcur = m + 1;
        if (A000464_mcur & 1) {
            seq_t s = 0;
            for (i = 0; i <= A000464_mcur; i++) s += A000464_pc[i];
            A000464_vals[(A000464_mcur - 1) / 2] = s;
        }
    }
    return A000464_vals[n];
}

seq_t a(idx_t n)
{
    seq_t r = A000464_a(n - 1);
    idx_t k = 4 * n - 1;
    for (idx_t i = 0; i < k; i++) r = r * 2;
    return r;
}
