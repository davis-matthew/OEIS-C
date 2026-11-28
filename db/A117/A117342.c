/*
 * A117342  Records in A113436.
 * https://oeis.org/A117342
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  hard, nonn
 * Formula:   search. a(n) is the n-th record value of A114536(m), the largest
 *            height of an integer divisor of x^m-1. For each m = 1, 2, 3,
 *            ..., the code multiplies together every subset of the cyclotomic
 *            polynomials Phi_d, d | m, and keeps the largest absolute
 *            coefficient. Each Phi_d is built as Prod_{e|d} (1...
 * Range:     u8 n <= 10, u16 n <= 12, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef long long rc_i64;

#define RC_MAXD 4096
#define RC_MAXREC 256

static rc_i64 rc_best;
static int rc_nd;
static int rc_stride;
static rc_i64 *rc_buf;
static int rc_deg[RC_MAXD];
static int rc_nzc[RC_MAXD];
static int *rc_nzpos[RC_MAXD];
static rc_i64 *rc_nzval[RC_MAXD];

static int rc_mu(int k)
{
    int r = 1;
    for (int p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return 0;
            r = -r;
        }
    }
    if (k > 1) r = -r;
    return r;
}

/* Cyclotomic polynomial up to sign: Prod_{e|d} (1 - x^e)^mu(d/e) */
static rc_i64 *rc_cyclo(int d, int *deg_out)
{
    int sz = 1;
    for (int e = 1; e <= d; e++) if (d % e == 0) sz += e;
    rc_i64 *p = (rc_i64 *)calloc((size_t)sz + 1, sizeof(rc_i64));
    int deg = 0;
    p[0] = 1;
    for (int e = 1; e <= d; e++) {
        if (d % e) continue;
        if (rc_mu(d / e) == 1) {
            deg += e;
            for (int i = deg; i >= e; i--) p[i] -= p[i - e];
        }
    }
    for (int e = 1; e <= d; e++) {
        if (d % e) continue;
        if (rc_mu(d / e) == -1) {
            for (int i = e; i <= deg; i++) p[i] += p[i - e];
            deg -= e;
        }
    }
    *deg_out = deg;
    return p;
}

static void rc_dfs(int start, int level, int deg)
{
    const rc_i64 *cur = rc_buf + (size_t)level * rc_stride;
    rc_i64 *nxt = rc_buf + (size_t)(level + 1) * rc_stride;
    for (int j = start; j < rc_nd; j++) {
        int nd = deg + rc_deg[j];
        int nz = rc_nzc[j];
        const int *pos = rc_nzpos[j];
        const rc_i64 *val = rc_nzval[j];
        for (int i = 0; i <= nd; i++) nxt[i] = 0;
        for (int k = 0; k < nz; k++) {
            rc_i64 c = val[k];
            rc_i64 *dst = nxt + pos[k];
            for (int i = 0; i <= deg; i++) dst[i] += c * cur[i];
        }
        rc_i64 b = rc_best;
        for (int i = 0; i <= nd; i++) {
            rc_i64 v = nxt[i] < 0 ? -nxt[i] : nxt[i];
            if (v > b) b = v;
        }
        rc_best = b;
        rc_dfs(j + 1, level + 1, nd);
    }
}

static rc_i64 rc_height(int m)
{
    int divs[RC_MAXD];
    int cnt = 0;
    for (int d = 1; d <= m; d++) if (m % d == 0) divs[cnt++] = d;
    rc_nd = cnt;
    for (int j = 0; j < cnt; j++) {
        int dg;
        rc_i64 *p = rc_cyclo(divs[j], &dg);
        int c = 0;
        for (int i = 0; i <= dg; i++) if (p[i] != 0) c++;
        rc_nzpos[j] = (int *)malloc(sizeof(int) * (size_t)(c > 0 ? c : 1));
        rc_nzval[j] = (rc_i64 *)malloc(sizeof(rc_i64) * (size_t)(c > 0 ? c : 1));
        c = 0;
        for (int i = 0; i <= dg; i++)
            if (p[i] != 0) { rc_nzpos[j][c] = i; rc_nzval[j][c] = p[i]; c++; }
        rc_nzc[j] = c;
        rc_deg[j] = dg;
        free(p);
    }
    /* densest factors first: factor at index k is multiplied 2^k times */
    for (int i = 1; i < cnt; i++) {
        int k = i;
        while (k > 0 && rc_nzc[k - 1] * (rc_deg[k - 1] + 1) < rc_nzc[k] * (rc_deg[k] + 1)) {
            int t; int *tp; rc_i64 *tv;
            t = rc_nzc[k]; rc_nzc[k] = rc_nzc[k - 1]; rc_nzc[k - 1] = t;
            t = rc_deg[k]; rc_deg[k] = rc_deg[k - 1]; rc_deg[k - 1] = t;
            tp = rc_nzpos[k]; rc_nzpos[k] = rc_nzpos[k - 1]; rc_nzpos[k - 1] = tp;
            tv = rc_nzval[k]; rc_nzval[k] = rc_nzval[k - 1]; rc_nzval[k - 1] = tv;
            k--;
        }
    }
    rc_stride = m + 2;
    rc_buf = (rc_i64 *)calloc((size_t)(cnt + 2) * (size_t)rc_stride, sizeof(rc_i64));
    rc_buf[0] = 1;
    rc_best = 1;
    rc_dfs(0, 0, 0);
    for (int j = 0; j < cnt; j++) { free(rc_nzpos[j]); free(rc_nzval[j]); }
    free(rc_buf);
    return rc_best;
}

static rc_i64 rc_recs[RC_MAXREC];
static int rc_nrec = 0;
static int rc_next_m = 1;
static rc_i64 rc_cur_max = 0;

seq_t a(idx_t n)
{
    if (n < 1 || n > (idx_t)RC_MAXREC) return (seq_t)0;
    while ((idx_t)rc_nrec < n) {
        rc_i64 h = rc_height(rc_next_m);
        rc_next_m++;
        if (h > rc_cur_max) {
            rc_cur_max = h;
            rc_recs[rc_nrec++] = h;
        }
    }
    return (seq_t)rc_recs[n - 1];
}
