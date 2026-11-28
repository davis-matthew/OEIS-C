/*
 * A306333  Last term in each generation of A306211.
 * https://oeis.org/A306333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = last term of generation n of A306211, where gen(1) =
 *            gen(2) = [1] and gen(m+1) = RUNS(gen(1)..gen(m)) = gen(m) (+)
 *            RUNS(gen(m)), merged at the joint. Computed exactly through a
 *            grammar compression: T(j,m) = RUNS^j(gen(m)) satisfies T(j,m+1)
 *            = T(j,m)[:-p] ++ M ++ T(j+1,m)[q:] with small p,...
 * Range:     u8 n <= 120, u16 n <= 120, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: full, pass, 120 terms through n = 120 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

#define A306333_K 64
#define A306333_LCAP ((uint64_t)1 << 62)
#define A306333_MMAX 512

typedef struct {
    uint64_t len;                 /* saturating length */
    uint32_t d[2 * A306333_K];    /* explicit if len <= K, else pre[K] ++ suf[K] */
} A306333_node;

static uint32_t *A306333_ans = NULL;
static idx_t A306333_have = 0;

static uint64_t A306333_sadd(uint64_t a, uint64_t b)
{
    if (a >= A306333_LCAP || b >= A306333_LCAP || a + b >= A306333_LCAP) return A306333_LCAP;
    return a + b;
}

static uint64_t A306333_ssub(uint64_t a, uint64_t b)
{
    if (a >= A306333_LCAP) return A306333_LCAP;
    return a > b ? a - b : 0;
}

/* element at index i from the start */
static uint32_t A306333_beg(const A306333_node *x, uint64_t i)
{
    if (x->len <= A306333_K) return x->d[i];
    if (i < A306333_K) return x->d[i];
    if (x->len < A306333_LCAP && x->len - 1 - i < A306333_K)
        return x->d[2 * A306333_K - 1 - (x->len - 1 - i)];
    return 0;
}

/* element at offset t from the end */
static uint32_t A306333_end(const A306333_node *x, uint64_t t)
{
    if (x->len <= A306333_K) return x->d[x->len - 1 - t];
    if (t < A306333_K) return x->d[2 * A306333_K - 1 - t];
    if (x->len < A306333_LCAP && x->len - 1 - t < A306333_K) return x->d[x->len - 1 - t];
    return 0;
}

/* out = L[:-p] ++ M ++ Rt[q:], of known length len */
static void A306333_build(A306333_node *out, const A306333_node *L, uint64_t p,
                          const uint32_t *M, size_t ml, const A306333_node *Rt,
                          uint64_t q, uint64_t len)
{
    uint64_t la = A306333_ssub(L->len, p), lb = A306333_ssub(Rt->len, q);
    uint64_t i;
    size_t k, idx = 0;
    out->len = len;
    if (len <= A306333_K) {
        for (i = 0; i < la; i++) out->d[idx++] = A306333_beg(L, i);
        for (k = 0; k < ml; k++) out->d[idx++] = M[k];
        for (i = q; i < Rt->len; i++) out->d[idx++] = A306333_beg(Rt, i);
        return;
    }
    /* prefix */
    for (i = 0; i < la && idx < A306333_K; i++) out->d[idx++] = A306333_beg(L, i);
    for (k = 0; k < ml && idx < A306333_K; k++) out->d[idx++] = M[k];
    for (i = q; i < Rt->len && idx < A306333_K; i++) out->d[idx++] = A306333_beg(Rt, i);
    /* suffix, filled from the end */
    idx = 0;
    for (i = 0; i < lb && idx < A306333_K; i++, idx++)
        out->d[2 * A306333_K - 1 - idx] = A306333_end(Rt, i);
    for (k = ml; k-- > 0 && idx < A306333_K; idx++)
        out->d[2 * A306333_K - 1 - idx] = M[k];
    for (i = 0; i < la && idx < A306333_K; i++, idx++)
        out->d[2 * A306333_K - 1 - idx] = A306333_end(L, p + i);
}

static size_t A306333_runs(const uint32_t *w, size_t wl, uint32_t *out)
{
    size_t i, n = 0;
    uint32_t len = 1;
    if (wl == 0) return 0;
    for (i = 0; i + 1 < wl; i++) {
        if (w[i] == w[i + 1]) len++;
        else { out[n++] = len; len = 1; }
    }
    out[n++] = len;
    return n;
}

/* RUNS applied to S = L[:-p] ++ M ++ Rt[q:], with RL = RUNS(L), RR = RUNS(Rt):
   result = RL[:-po] ++ Mo ++ RR[qo:] */
static void A306333_rstep(const A306333_node *L, uint64_t p, const uint32_t *M, size_t ml,
                          const A306333_node *Rt, uint64_t q,
                          const A306333_node *RL, const A306333_node *RR,
                          uint64_t *po, uint32_t *Mo, size_t *mlo, uint64_t *qo)
{
    uint32_t W[2 * A306333_K + A306333_MMAX + 8];
    size_t wl = 0, k;
    uint64_t la = A306333_ssub(L->len, p), lb = A306333_ssub(Rt->len, q);
    if (la == 0) {
        *po = RL->len;
    } else {
        uint64_t t = p, u, cnt;
        uint32_t v = A306333_end(L, p);
        while (t + 1 < L->len && A306333_end(L, t + 1) == v) t++;
        for (u = t + 1; u-- > p;) W[wl++] = A306333_end(L, u);
        if (t + 1 >= L->len) *po = RL->len;
        else {
            cnt = 1;
            for (u = 0; u < t; u++)
                if (A306333_end(L, u) != A306333_end(L, u + 1)) cnt++;
            *po = cnt;
        }
    }
    for (k = 0; k < ml; k++) W[wl++] = M[k];
    if (lb == 0) {
        *qo = RR->len;
    } else {
        uint64_t e = q + 1, u, cnt;
        uint32_t v = A306333_beg(Rt, q);
        while (e < Rt->len && A306333_beg(Rt, e) == v) e++;
        for (u = q; u < e; u++) W[wl++] = A306333_beg(Rt, u);
        if (e >= Rt->len) *qo = RR->len;
        else {
            cnt = 1;
            for (u = 0; u + 1 < e; u++)
                if (A306333_beg(Rt, u) != A306333_beg(Rt, u + 1)) cnt++;
            *qo = cnt;
        }
    }
    *mlo = A306333_runs(W, wl, Mo);
}

static void A306333_compute(idx_t N)
{
    size_t JC = (size_t)N + 4, j;
    A306333_node *prev = (A306333_node *)malloc(sizeof(A306333_node) * JC);
    A306333_node *cur = (A306333_node *)malloc(sizeof(A306333_node) * JC);
    uint32_t *ans = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)N + 3));
    uint32_t M[A306333_MMAX], M2[A306333_MMAX];
    idx_t m;
    if (!prev || !cur || !ans) { free(prev); free(cur); free(ans); return; }
    ans[0] = 0; ans[1] = 1; ans[2] = 1;
    for (j = 0; j < JC; j++) { prev[j].len = 1; prev[j].d[0] = 1; }   /* gen 2 = [1] */
    for (m = 2; m < N; m++) {
        uint64_t p, q;
        size_t ml = 0;
        uint32_t c = ans[m - 1], first = A306333_beg(&prev[0], 0);
        if (c != first) { p = 0; q = 0; }
        else {
            uint64_t f = 1;
            uint32_t e = A306333_end(&prev[0], 0);
            while (f < prev[0].len && A306333_beg(&prev[0], f) == first) f++;
            p = 1; q = 1; M[0] = e + (uint32_t)f; ml = 1;
        }
        A306333_build(&cur[0], &prev[0], p, M, ml, &prev[1], q,
                      A306333_sadd(A306333_sadd(A306333_ssub(prev[0].len, p), ml),
                                   A306333_ssub(prev[1].len, q)));
        for (j = 0; j + 1 < JC; j++) {
            if (cur[j].len <= A306333_K) {
                cur[j + 1].len = A306333_runs(cur[j].d, (size_t)cur[j].len, cur[j + 1].d);
            } else {
                uint64_t p2, q2, len;
                size_t ml2;
                if (j + 2 >= JC) break;
                A306333_rstep(&prev[j], p, M, ml, &prev[j + 1], q,
                              &prev[j + 1], &prev[j + 2], &p2, M2, &ml2, &q2);
                len = A306333_sadd(A306333_sadd(A306333_ssub(prev[j + 1].len, p2), ml2),
                                   A306333_ssub(prev[j + 2].len, q2));
                A306333_build(&cur[j + 1], &prev[j + 1], p2, M2, ml2, &prev[j + 2], q2, len);
                p = p2; q = q2; ml = ml2;
                for (size_t k = 0; k < ml2; k++) M[k] = M2[k];
            }
        }
        ans[m + 1] = A306333_end(&cur[0], 0);
        { A306333_node *t = prev; prev = cur; cur = t; }
    }
    free(prev); free(cur);
    free(A306333_ans);
    A306333_ans = ans;
    A306333_have = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > A306333_have) A306333_compute(n < 128 ? (idx_t)128 : n + 8);
    if (n > A306333_have) return (seq_t)0;
    return (seq_t)A306333_ans[(size_t)n];
}
