/*
 * A166735  Superabundant numbers (A004394) that are not highly composite
 *          (A002182).
 * https://oeis.org/A166735
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th superabundant number (A004394) that is not highly
 *            composite (A002182). Computed by search: the superabundant
 *            numbers come from a Pareto build over (m, sigma(m)/m). The
 *            highly composite numbers up to A004394(1023) come from a Pareto
 *            build over (m, d(m)). Each of the first 1023 superabu...
 * Range:     u8 none, u16 none, u32 n <= 1, u64 n <= 12, u128 n <= 61,
 *            big any n
 * Validated: full, pass, 574 terms through n = 574 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

typedef struct { long double x, y; int32_t node; } sa_st;
typedef struct { int32_t parent; uint32_t p, e; } sa_nd;

static sa_nd *sa_nodes = NULL;
static size_t sa_nn = 0, sa_ncap = 0;
static int32_t *sa_terms = NULL;
static size_t sa_nterms = 0;
static long double sa_L = 0;

#define SA_EPS 1e-16L

static int32_t sa_mk_node(int32_t parent, uint32_t p, uint32_t e) {
    if (sa_nn == sa_ncap) {
        sa_ncap = sa_ncap ? 2 * sa_ncap : 4096;
        sa_nodes = (sa_nd *)realloc(sa_nodes, sa_ncap * sizeof(sa_nd));
    }
    sa_nodes[sa_nn].parent = parent;
    sa_nodes[sa_nn].p = p;
    sa_nodes[sa_nn].e = e;
    return (int32_t)sa_nn++;
}

static void sa_build(long double L) {
    size_t lim = (size_t)(4 * L) + 100, i, j, np = 0, nuse = 0, ns, k;
    char *comp = (char *)calloc(lim + 1, 1);
    uint32_t *pr;
    long double th = 0;
    uint64_t R, R2;
    sa_st *st;
    long double elp[64], g[64];
    size_t idx[64];

    for (i = 2; i * i <= lim; i++)
        if (!comp[i])
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
    pr = (uint32_t *)malloc((lim + 1) * sizeof(uint32_t));
    for (i = 2; i <= lim; i++)
        if (!comp[i]) pr[np++] = (uint32_t)i;
    free(comp);

    while (nuse < np && th + logl((long double)pr[nuse]) <= L) {
        th += logl((long double)pr[nuse]);
        nuse++;
    }
    R = nuse < np ? pr[nuse] : pr[np - 1];
    R2 = R * R;

    sa_nn = 0;
    ns = 1;
    st = (sa_st *)malloc(sizeof(sa_st));
    st[0].x = 0; st[0].y = 0; st[0].node = -1;

    for (k = 0; k < nuse; k++) {
        uint64_t p = pr[k], pk = 1;
        int cap = 0, e;
        long double lp = logl((long double)p), base = log1pl(-1.0L / (long double)p);
        long double best = -1;
        size_t nn = 0;
        sa_st *nx;

        while (pk * p <= R2 && cap < 63) { pk *= p; cap++; }
        for (e = 0; e <= cap; e++) {
            elp[e] = e * lp;
            g[e] = e ? log1pl(-powl((long double)p, -(long double)(e + 1))) - base : 0;
            idx[e] = 0;
        }
        nx = (sa_st *)malloc(ns * (size_t)(cap + 1) * sizeof(sa_st));
        for (;;) {
            int be = -1;
            long double bx = 0, by = 0;
            for (e = 0; e <= cap; e++) {
                long double x, y;
                if (idx[e] >= ns) continue;
                x = st[idx[e]].x + elp[e];
                if (x > L) { idx[e] = ns; continue; }
                y = st[idx[e]].y + g[e];
                if (be < 0 || x < bx || (x == bx && y > by)) { be = e; bx = x; by = y; }
            }
            if (be < 0) break;
            if (by > best + SA_EPS) {
                nx[nn].x = bx;
                nx[nn].y = by;
                nx[nn].node = be ? sa_mk_node(st[idx[be]].node, (uint32_t)p, (uint32_t)be)
                                 : st[idx[be]].node;
                nn++;
                best = by;
            }
            idx[be]++;
        }
        free(st);
        st = nx;
        ns = nn;
    }
    free(pr);

    free(sa_terms);
    sa_terms = (int32_t *)malloc((ns ? ns : 1) * sizeof(int32_t));
    for (i = 0; i < ns; i++) sa_terms[i] = st[i].node;
    sa_nterms = ns;
    free(st);
    sa_L = L;
}

/* ---- highly composite frontier ---- */
typedef unsigned __int128 hc_u128;
typedef struct { long double x; hc_u128 y; int32_t node; } hc_st;
typedef struct { int32_t parent; uint16_t k; uint16_t e; } hc_nd;

#define HC_NP 168
#define SA_CHECK 1023

static uint32_t hc_nonh[SA_CHECK + 1];
static size_t hc_nnon = 0;
static int hc_done = 0;

static void hc_compute(void) {
    uint32_t pr[HC_NP];
    int np = 0, c, d, k;
    long double xmax = 0, L, th = 0;
    int32_t nd;
    hc_nd *nodes = NULL;
    size_t nn = 0, ncap = 0, ns, i, j;
    hc_st *st;
    uint16_t *hv;
    int nuse = 0;

    while (sa_nterms < SA_CHECK) sa_build(sa_L == 0 ? 16.0L : 2 * sa_L);

    for (c = 2; c < 1000 && np < HC_NP; c++) {
        int ok = 1;
        for (d = 2; d * d <= c; d++) if (c % d == 0) { ok = 0; break; }
        if (ok) pr[np++] = (uint32_t)c;
    }

    for (nd = sa_terms[SA_CHECK - 1]; nd >= 0; nd = sa_nodes[nd].parent)
        xmax += (long double)sa_nodes[nd].e * logl((long double)sa_nodes[nd].p);
    L = xmax + 1e-9L;

    while (nuse < np && th + logl((long double)pr[nuse]) <= L) {
        th += logl((long double)pr[nuse]);
        nuse++;
    }

    ns = 1;
    st = (hc_st *)malloc(sizeof(hc_st));
    st[0].x = 0; st[0].y = 1; st[0].node = -1;
    th = 0;

    for (k = 0; k < nuse; k++) {
        long double lp = logl((long double)pr[k]);
        int cap, e;
        long double *elp;
        size_t *idx;
        hc_st *nx;
        hc_u128 best = 0;
        size_t nk = 0;

        th += lp;
        cap = (int)(L / th) + 1;
        if (cap > 700) cap = 700;
        elp = (long double *)malloc((size_t)(cap + 1) * sizeof(long double));
        idx = (size_t *)malloc((size_t)(cap + 1) * sizeof(size_t));
        for (e = 0; e <= cap; e++) { elp[e] = e * lp; idx[e] = 0; }
        nx = (hc_st *)malloc(ns * (size_t)(cap + 1) * sizeof(hc_st));
        for (;;) {
            int be = -1;
            long double bx = 0;
            hc_u128 by = 0;
            for (e = 0; e <= cap; e++) {
                long double x;
                hc_u128 y;
                if (idx[e] >= ns) continue;
                x = st[idx[e]].x + elp[e];
                if (x > L) { idx[e] = ns; continue; }
                y = st[idx[e]].y * (hc_u128)(e + 1);
                if (be < 0 || x < bx || (x == bx && y > by)) { be = e; bx = x; by = y; }
            }
            if (be < 0) break;
            if (by > best) {
                nx[nk].x = bx;
                nx[nk].y = by;
                if (be) {
                    if (nn == ncap) {
                        ncap = ncap ? 2 * ncap : 4096;
                        nodes = (hc_nd *)realloc(nodes, ncap * sizeof(hc_nd));
                    }
                    nodes[nn].parent = st[idx[be]].node;
                    nodes[nn].k = (uint16_t)k;
                    nodes[nn].e = (uint16_t)be;
                    nx[nk].node = (int32_t)nn++;
                } else {
                    nx[nk].node = st[idx[be]].node;
                }
                nk++;
                best = by;
            }
            idx[be]++;
        }
        free(elp);
        free(idx);
        free(st);
        st = nx;
        ns = nk;
    }

    hv = (uint16_t *)calloc(ns * (size_t)np + 1, sizeof(uint16_t));
    for (i = 0; i < ns; i++)
        for (nd = st[i].node; nd >= 0; nd = nodes[nd].parent)
            hv[i * (size_t)np + nodes[nd].k] = nodes[nd].e;

    hc_nnon = 0;
    for (i = 0; i < SA_CHECK; i++) {
        uint16_t v[HC_NP];
        long double x = 0;
        int found = 0;
        memset(v, 0, sizeof(v));
        for (nd = sa_terms[i]; nd >= 0; nd = sa_nodes[nd].parent) {
            int q;
            x += (long double)sa_nodes[nd].e * logl((long double)sa_nodes[nd].p);
            for (q = 0; q < np; q++)
                if (pr[q] == sa_nodes[nd].p) { v[q] = (uint16_t)sa_nodes[nd].e; break; }
        }
        for (j = 0; j < ns; j++) {
            long double df = st[j].x - x;
            if (df < 0) df = -df;
            if (df < 1e-9L && memcmp(v, hv + j * (size_t)np, (size_t)np * sizeof(uint16_t)) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) hc_nonh[hc_nnon++] = (uint32_t)(i + 1);
    }
    free(hv);
    free(st);
    free(nodes);
    hc_done = 1;
}

seq_t a(idx_t n) {
    seq_t r = 1;
    int32_t nd;
    size_t k;
    if (!hc_done) hc_compute();
    if (n <= hc_nnon) k = hc_nonh[n - 1];
    else k = (size_t)n + 449;
    while (sa_nterms < k) sa_build(sa_L == 0 ? 16.0L : 2 * sa_L);
    for (nd = sa_terms[k - 1]; nd >= 0; nd = sa_nodes[nd].parent) {
        uint32_t e;
        for (e = 0; e < sa_nodes[nd].e; e++) r *= (seq_t)sa_nodes[nd].p;
    }
    return r;
}
