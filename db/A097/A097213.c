/*
 * A097213  Members of A097212, excluding highly composite numbers (A002182).
 * https://oeis.org/A097213
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: walk the numbers with nonincreasing prime exponents
 *            (A025487) in increasing order; keep each new record of
 *            A076078(m) = Sum_{d|m} mu(m/d)*(2^tau(d)-1) (that list is
 *            A097212); drop the records of tau (A002182, highly composite
 *            numbers)
 * Range:     u8 n <= 1, u16 n <= 7, u32 n <= 24, u64 n <= 67, u128 n <= 171,
 *            big any n
 * Validated: full, pass, 171 terms through n = 171 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef struct { long long e; long long c; } A097213_Term;
typedef struct { seq_t v; long long D; } A097213_Cand;

#define A097213_NP 128
#define A097213_MAXOUT 2048

static int A097213_P[A097213_NP];
static long long A097213_binom[64][64];
static seq_t A097213_outs[A097213_MAXOUT];
static int A097213_nout = 0;
static seq_t A097213_L;
static long long A097213_Dprev = 0;
static bool A097213_inited = false;
static A097213_Term *A097213_rec = NULL;
static int A097213_recn = 0;

static seq_t A097213_Lq[A097213_NP];
static seq_t A097213_Lprev;
static long long A097213_gDprev;
static A097213_Cand *A097213_gc = NULL;
static size_t A097213_gcnt = 0;
static bool A097213_gfill = false;

static void A097213_dfs(int idx, int maxe, seq_t v, long long D) {
    if (v > A097213_Lprev && D + 4 >= A097213_gDprev) {
        if (A097213_gfill) {
            A097213_gc[A097213_gcnt].v = v;
            A097213_gc[A097213_gcnt].D = D;
        }
        A097213_gcnt++;
    }
    if (idx >= A097213_NP) return;
    seq_t w = v;
    for (int e = 1; e <= maxe; e++) {
        if (w > A097213_Lq[idx]) break;
        w *= A097213_P[idx];
        A097213_dfs(idx + 1, e, w, D * (e + 1));
    }
}

static int A097213_term_cmp(const void *x, const void *y) {
    const A097213_Term *a = (const A097213_Term *)x;
    const A097213_Term *b = (const A097213_Term *)y;
    if (a->e > b->e) return -1;
    if (a->e < b->e) return 1;
    return 0;
}

/* builds terms (exponent, coef) of A076078(n) = sum coef * 2^exponent */
static bool A097213_build(const int *ex, int k, A097213_Term **out, int *nt) {
    if (k > 58) return false;
    if (k == 0) {
        A097213_Term *t = (A097213_Term *)malloc(sizeof(A097213_Term));
        t->e = 0; t->c = 1;
        *out = t; *nt = 1;
        return true;
    }
    int ge[64], gc[64], G = 0;
    for (int i = 0; i < k; i++) {
        if (G > 0 && ge[G - 1] == ex[i]) gc[G - 1]++;
        else { ge[G] = ex[i]; gc[G] = 1; G++; }
    }
    long long T = 1;
    for (int g = 0; g < G; g++) T *= (gc[g] + 1);
    A097213_Term *t = (A097213_Term *)malloc(sizeof(A097213_Term) * (size_t)T);
    int j[64];
    for (int g = 0; g < G; g++) j[g] = 0;
    for (long long q = 0; q < T; q++) {
        long long coef = 1, ee = 1;
        for (int g = 0; g < G; g++) {
            long long b = A097213_binom[gc[g]][j[g]];
            if (j[g] & 1) b = -b;
            coef *= b;
            for (int i = 0; i < j[g]; i++) ee *= ge[g];
            for (int i = 0; i < gc[g] - j[g]; i++) ee *= (ge[g] + 1);
        }
        t[q].e = ee; t[q].c = coef;
        for (int g = 0; g < G; g++) {
            if (++j[g] <= gc[g]) break;
            j[g] = 0;
        }
    }
    *out = t; *nt = (int)T;
    return true;
}

/* sign of A(a) - A(b) */
static int A097213_cmp(const A097213_Term *a, int na, const A097213_Term *b, int nb) {
    int m = na + nb;
    A097213_Term *z = (A097213_Term *)malloc(sizeof(A097213_Term) * (size_t)m);
    long long *suf = (long long *)malloc(sizeof(long long) * (size_t)(m + 1));
    for (int i = 0; i < na; i++) z[i] = a[i];
    for (int i = 0; i < nb; i++) { z[na + i].e = b[i].e; z[na + i].c = -b[i].c; }
    qsort(z, (size_t)m, sizeof(A097213_Term), A097213_term_cmp);
    suf[m] = 0;
    for (int i = m - 1; i >= 0; i--) suf[i] = suf[i + 1] + (z[i].c < 0 ? -z[i].c : z[i].c);
    __int128 r = 0;
    long long ecur = z[0].e;
    int res = 0;
    bool decided = false;
    int i = 0;
    while (i < m) {
        long long e = z[i].e;
        long long gap = ecur - e;
        if (r != 0 && gap > 0) {
            __int128 ar = r < 0 ? -r : r;
            if (ar > (__int128)suf[i] || gap >= 64) { res = r > 0 ? 1 : -1; decided = true; break; }
            r *= ((__int128)1 << gap);
        }
        ecur = e;
        while (i < m && z[i].e == e) { r += z[i].c; i++; }
        __int128 ar = r < 0 ? -r : r;
        if (ar > (__int128)suf[i]) { res = r > 0 ? 1 : -1; decided = true; break; }
    }
    if (!decided) res = (r > 0) ? 1 : (r < 0 ? -1 : 0);
    free(z); free(suf);
    return res;
}

static void A097213_run_pass(seq_t L) {
    A097213_Lprev = A097213_L;
    A097213_L = L;
    A097213_gDprev = A097213_Dprev;
    for (int i = 0; i < A097213_NP; i++) A097213_Lq[i] = L / A097213_P[i];
    A097213_gfill = false;
    A097213_gcnt = 0;
    A097213_dfs(0, 1000000, (seq_t)1, 1);
    size_t cnt = A097213_gcnt;
    if (cnt == 0) { A097213_Dprev = A097213_gDprev; return; }
    A097213_Cand *c = mem_new(A097213_Cand, cnt);
    A097213_gc = c;
    A097213_gfill = true;
    A097213_gcnt = 0;
    A097213_dfs(0, 1000000, (seq_t)1, 1);

    /* shell sort by v */
    for (size_t gap = cnt / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < cnt; i++) {
            A097213_Cand tmp = c[i];
            size_t j = i;
            while (j >= gap && c[j - gap].v > tmp.v) { c[j] = c[j - gap]; j -= gap; }
            c[j] = tmp;
        }
    }

    long long maxD = A097213_Dprev;
    for (size_t idx = 0; idx < cnt; idx++) {
        long long D = c[idx].D;
        if (D + 4 < maxD) continue;
        bool isHCN = D > maxD;
        int ex[64], k = 0;
        seq_t t = c[idx].v;
        for (int i = 0; i < A097213_NP && t > 1; i++) {
            int e = 0;
            while (t % A097213_P[i] == 0) { t /= A097213_P[i]; e++; }
            if (e == 0) break;
            ex[k++] = e;
        }
        A097213_Term *terms = NULL; int nt = 0;
        bool ok = A097213_build(ex, k, &terms, &nt);
        if (ok) {
            int s = 1;
            if (A097213_recn > 0) s = A097213_cmp(terms, nt, A097213_rec, A097213_recn);
            if (s > 0) {
                if (!isHCN && A097213_nout < A097213_MAXOUT)
                    A097213_outs[A097213_nout++] = c[idx].v;
                free(A097213_rec);
                A097213_rec = terms;
                A097213_recn = nt;
            } else {
                free(terms);
            }
        }
        if (D > maxD) maxD = D;
    }
    A097213_Dprev = maxD;
    mem_free(c);
    A097213_gc = NULL;
}

static void A097213_init(void) {
    int cnt = 0;
    for (int x = 2; cnt < A097213_NP; x++) {
        bool pr = true;
        for (int d = 2; d * d <= x; d++) if (x % d == 0) { pr = false; break; }
        if (pr) A097213_P[cnt++] = x;
    }
    for (int i = 0; i < 64; i++) {
        A097213_binom[i][0] = 1;
        for (int j = 1; j <= i; j++)
            A097213_binom[i][j] = A097213_binom[i - 1][j - 1] + (j <= i - 1 ? A097213_binom[i - 1][j] : 0);
    }
    A097213_L = (seq_t)0;
    A097213_inited = true;
    A097213_run_pass((seq_t)200);
}

seq_t a(idx_t n) {
    if (n < 1 || n > A097213_MAXOUT) return (seq_t)0;
    if (!A097213_inited) A097213_init();
    while ((idx_t)A097213_nout < n) {
        seq_t L8 = A097213_L * 8;
        if (L8 / 8 != A097213_L || L8 <= A097213_L) {
            /* overflow of a fixed-width seq_t: do a final pass up to its max */
            seq_t mx = (seq_t)0 - 1;
            if (A097213_L == mx) return (seq_t)0;
            L8 = mx;
        }
        A097213_run_pass(L8);
    }
    return A097213_outs[n - 1];
}
