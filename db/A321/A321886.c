/*
 * A321886  Irregular triangle read by rows where T(H(u),H(v)) is the
 *          coefficient of m(v) in f(u), where H is Heinz number, m is
 *          monomial symmetric functions, and f is forgotten symmetric
 *          functions.
 * https://oeis.org/A321886
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabf
 * Formula:   a(n) = T(r,c): the coefficient of m(v) in f(u) = omega(m(u)),
 *            where u has Heinz number r, and v is the c-th partition of |u|
 *            in increasing Heinz order. m(u) is expanded in the e basis by
 *            unitriangular inversion of the 0-1 matrix counts. omega maps e
 *            to h, and h(lambda) is expanded into m by nonne...
 * Range:     i8 n <= 83, i16 n <= 83, i32 n <= 83, i64 n <= 83, i128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* ---- matrix counting with given row sums / column sums ---- */
static int c_nl, c_nc, c_bin;
static int c_lam[128], c_mu[128];
static long long c_rad[128];
static seq_t *c_memo;

static seq_t c_dist(int i, int j, int r, long long code);

static seq_t c_rec(int i, long long code)
{
    if (i == c_nl) return (code == 0) ? 1 : 0;
    if (c_memo[code] != 0) return c_memo[code] - 1;
    seq_t v = c_dist(i, 0, c_lam[i], code);
    c_memo[code] = v + 1;
    return v;
}

static seq_t c_dist(int i, int j, int r, long long code)
{
    if (j == c_nc) return (r == 0) ? c_rec(i + 1, code) : 0;
    int rem = (int)((code / c_rad[j]) % (c_mu[j] + 1));
    int mx = rem < r ? rem : r;
    if (c_bin && mx > 1) mx = 1;
    seq_t s = 0;
    int c;
    for (c = 0; c <= mx; c++)
        s += c_dist(i, j + 1, r - c, code - (long long)c * c_rad[j]);
    return s;
}

static seq_t count_mats(const int *lam, int nl, const int *mu, int nc, int bin)
{
    int i;
    long long size = 1, code = 0;
    c_nl = nl; c_nc = nc; c_bin = bin;
    for (i = 0; i < nl; i++) c_lam[i] = lam[i];
    for (i = 0; i < nc; i++) {
        c_mu[i] = mu[i];
        c_rad[i] = size;
        code += (long long)mu[i] * size;
        size *= (mu[i] + 1);
    }
    c_memo = mem_new(seq_t, (size_t)size);
    seq_t r = c_rec(0, code);
    mem_free(c_memo);
    c_memo = NULL;
    return r;
}

/* ---- partitions ---- */
static uint64_t part_count(int w)
{
    uint64_t *d = (uint64_t *)calloc((size_t)w + 1, sizeof(uint64_t));
    int k, s;
    uint64_t r;
    d[0] = 1;
    for (k = 1; k <= w; k++)
        for (s = k; s <= w; s++) d[s] += d[s - k];
    r = d[w];
    free(d);
    return r;
}

static int g_w, g_cnt;
static int *g_parts, *g_len;
static int g_cur[128];

static void gen_rec(int depth, int remaining, int mx)
{
    if (remaining == 0) {
        int k;
        for (k = 0; k < depth; k++) g_parts[g_cnt * g_w + k] = g_cur[k];
        g_len[g_cnt] = depth;
        g_cnt++;
        return;
    }
    int p;
    for (p = (remaining < mx ? remaining : mx); p >= 1; p--) {
        g_cur[depth] = p;
        gen_rec(depth + 1, remaining - p, p);
    }
}

static int small_prime_index(uint64_t p)
{
    int idx = 0;
    uint64_t q, d;
    for (q = 2; q <= p; q++) {
        bool pr = true;
        for (d = 2; d * d <= q; d++) if (q % d == 0) { pr = false; break; }
        if (pr) idx++;
    }
    return idx;
}

/* weight of Heinz number r, filling parts (descending) if non-null */
static int heinz_weight(uint64_t r, int *parts, int *np)
{
    int w = 0, k = 0;
    uint64_t d;
    int tmp[128];
    for (d = 2; d * d <= r; d++) {
        if (r % d == 0) {
            int ix = small_prime_index(d);
            while (r % d == 0) { r /= d; w += ix; if (k < 128) tmp[k] = ix; k++; }
        }
    }
    if (r > 1) {
        int ix = small_prime_index(r);
        w += ix; if (k < 128) tmp[k] = ix; k++;
    }
    if (parts) {
        int i;
        for (i = 0; i < k; i++) parts[i] = tmp[k - 1 - i]; /* ascending by prime -> reverse */
        *np = k;
    }
    return w;
}

static uint64_t row_r = 0;
static seq_t *row_vals = NULL;
static uint64_t row_len = 0;

static void compute_row(uint64_t r)
{
    int w, np, cnt, s, m, i, c;
    int up[128];
    w = heinz_weight(r, up, &np);
    if (row_vals) { mem_free(row_vals); row_vals = NULL; }
    if (w == 0) {
        row_vals = mem_new(seq_t, 1);
        row_vals[0] = 1;
        row_len = 1; row_r = r;
        return;
    }
    cnt = (int)part_count(w);
    g_w = w; g_cnt = 0;
    g_parts = (int *)calloc((size_t)cnt * w, sizeof(int));
    g_len = (int *)calloc((size_t)cnt, sizeof(int));
    gen_rec(0, w, w);

    int *cj = (int *)calloc((size_t)cnt, sizeof(int));
    for (s = 0; s < cnt; s++) {
        int conj[128];
        int L = g_len[s], j;
        int first = g_parts[s * w];
        for (j = 0; j < first; j++) {
            int t = 0;
            for (i = 0; i < L; i++) if (g_parts[s * w + i] > j) t++;
            conj[j] = t;
        }
        for (m = 0; m < cnt; m++) {
            if (g_len[m] != first) continue;
            bool eq = true;
            for (j = 0; j < first; j++) if (g_parts[m * w + j] != conj[j]) { eq = false; break; }
            if (eq) { cj[s] = m; break; }
        }
    }

    int ui = 0;
    for (m = 0; m < cnt; m++) {
        if (g_len[m] != np) continue;
        bool eq = true;
        for (i = 0; i < np; i++) if (g_parts[m * w + i] != up[i]) { eq = false; break; }
        if (eq) { ui = m; break; }
    }

    seq_t *Bt = mem_new(seq_t, (size_t)cnt * cnt);
    seq_t *x = mem_new(seq_t, (size_t)cnt);
    for (m = 0; m < cnt; m++) {
        seq_t v = (m == ui) ? 1 : 0;
        for (s = 0; s < m; s++) {
            if (x[s] == 0) continue;
            seq_t b = count_mats(&g_parts[cj[s] * w], g_len[cj[s]],
                                 &g_parts[m * w], g_len[m], 1);
            v -= x[s] * b;
        }
        x[m] = v;
    }

    /* Heinz order of columns */
    uint64_t *hz = (uint64_t *)calloc((size_t)cnt, sizeof(uint64_t));
    int *ord = (int *)calloc((size_t)cnt, sizeof(int));
    uint64_t *pr = (uint64_t *)calloc((size_t)w + 1, sizeof(uint64_t));
    {
        int found = 0;
        uint64_t q = 2;
        while (found < w) {
            bool isp = true;
            uint64_t d;
            for (d = 2; d * d <= q; d++) if (q % d == 0) { isp = false; break; }
            if (isp) { found++; pr[found] = q; }
            q++;
        }
    }
    for (m = 0; m < cnt; m++) {
        uint64_t h = 1;
        for (i = 0; i < g_len[m]; i++) h *= pr[g_parts[m * w + i]];
        hz[m] = h;
        ord[m] = m;
    }
    for (i = 1; i < cnt; i++) {
        int t = ord[i], j = i - 1;
        while (j >= 0 && hz[ord[j]] > hz[t]) { ord[j + 1] = ord[j]; j--; }
        ord[j + 1] = t;
    }

    row_vals = mem_new(seq_t, (size_t)cnt);
    for (c = 0; c < cnt; c++) {
        int vi = ord[c];
        seq_t t = 0;
        for (s = 0; s < cnt; s++) {
            if (x[s] == 0) continue;
            seq_t nn = count_mats(&g_parts[cj[s] * w], g_len[cj[s]],
                                  &g_parts[vi * w], g_len[vi], 0);
            t += x[s] * nn;
        }
        row_vals[c] = t;
    }
    row_len = (uint64_t)cnt;
    row_r = r;

    mem_free(Bt);
    mem_free(x);
    free(hz); free(ord); free(pr); free(cj);
    free(g_parts); free(g_len);
}

seq_t a(idx_t n)
{
    uint64_t r = 1, cum = 0;
    if (n < 1) return 0;
    for (;;) {
        int w = heinz_weight(r, NULL, NULL);
        uint64_t len = part_count(w);
        if (n <= cum + len) break;
        cum += len;
        r++;
    }
    if (!(row_vals && row_r == r)) compute_row(r);
    return row_vals[(size_t)(n - cum - 1)];
}
