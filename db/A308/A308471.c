/*
 * A308471  Lowest outliers for A057660.
 * https://oeis.org/A308471
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Enumerate products of primorials (A025487) up to a bound
 *            L. Prune branches that cannot reach a record low of
 *            A057660(m)/(m^2-m+1) = (m^2/(m^2-m+1)) * Prod_{p^e||m}
 *            (p+p^(-2e))/(p+1). Keep the records, using exact comparison when
 *            seq_t is big enough. Raise L until n records are found
 * Range:     u8 n <= 10, u16 n <= 21, u32 n <= 45, u64 n <= 93, u128 n <= 189,
 *            big any n
 * Validated: full, pass, 215 terms through n = 215 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A308471_NP 200
#define A308471_D 10000000ULL

static int A308471_pr[A308471_NP];
static int A308471_np = 0;
static int A308471_big = -1;
static int A308471_bits = 0;
static seq_t A308471_mx;

typedef struct { long double v, r; } A308471_ce;
static A308471_ce *A308471_C = NULL;
static long double *A308471_Pm = NULL;
static size_t A308471_cn = 0, A308471_ccap = 0;

static seq_t *A308471_Vm = NULL, *A308471_VS = NULL;
static long double *A308471_Vr = NULL;
static size_t A308471_vn = 0, A308471_vcap = 0;

static seq_t *A308471_recs = NULL;
static size_t A308471_recn = 0;
static seq_t A308471_L;
static long double A308471_Lf = 0.0L;
static bool A308471_haveL = false;

static void A308471_init(void)
{
    if (A308471_np) return;
    for (int c = 2; A308471_np < A308471_NP; ++c) {
        bool ok = true;
        for (int i = 0; i < A308471_np; ++i)
            if (c % A308471_pr[i] == 0) { ok = false; break; }
        if (ok) A308471_pr[A308471_np++] = c;
    }
    seq_t x = (seq_t)1;
    int b = 0;
    while (b < 300) {
        x = (seq_t)(x * (seq_t)2);
        ++b;
        if (x == (seq_t)0) break;
    }
    A308471_big = (x != (seq_t)0) ? 1 : 0;
    A308471_bits = b;
    if (!A308471_big) A308471_mx = (seq_t)((seq_t)0 - (seq_t)1);
}

static long double A308471_g(int p, int e)
{
    long double pf = (long double)p, t = 1.0L;
    for (int i = 0; i < 2 * e; ++i) t /= pf;
    return (pf + t) / (pf + 1.0L);
}

static long double A308471_ratio(long double G, long double mf)
{
    return G / (1.0L - 1.0L / mf + 1.0L / (mf * mf));
}

static void A308471_cpush(long double v, long double r)
{
    if (A308471_cn == A308471_ccap) {
        size_t nc = A308471_ccap ? A308471_ccap * 2 : 4096;
        A308471_C = (A308471_ce *)realloc(A308471_C, nc * sizeof(A308471_ce));
        A308471_ccap = nc;
    }
    A308471_C[A308471_cn].v = v;
    A308471_C[A308471_cn].r = r;
    A308471_cn++;
}

static void A308471_cdfs(int i, int maxe, uint64_t d, int *ex, long double Lf)
{
    long double Pk = 1.0L;
    for (int k = 0; k < A308471_np; ++k) {
        long double v = (long double)d * Pk;
        if (v > Lf * 1.0001L) break;
        long double G = 1.0L;
        int len = i > k ? i : k;
        for (int t = 0; t < len; ++t)
            G *= A308471_g(A308471_pr[t], ex[t] + (t < k ? 1 : 0));
        A308471_cpush(v, A308471_ratio(G, v));
        Pk *= (long double)A308471_pr[k];
    }
    if (i >= A308471_np) return;
    uint64_t p = (uint64_t)A308471_pr[i], dd = d;
    for (int e = 1; e <= maxe; ++e) {
        if (dd > A308471_D / p) break;
        dd *= p;
        ex[i] = e;
        A308471_cdfs(i + 1, e, dd, ex, Lf);
        ex[i] = 0;
    }
}

static int A308471_ccmp(const void *a, const void *b)
{
    long double x = ((const A308471_ce *)a)->v, y = ((const A308471_ce *)b)->v;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static void A308471_buildC(long double Lf)
{
    int ex[A308471_NP];
    for (int i = 0; i < A308471_NP; ++i) ex[i] = 0;
    A308471_cn = 0;
    A308471_cdfs(0, 1000, 1ULL, ex, Lf);
    qsort(A308471_C, A308471_cn, sizeof(A308471_ce), A308471_ccmp);
    free(A308471_Pm);
    A308471_Pm = (long double *)malloc((A308471_cn + 1) * sizeof(long double));
    long double best = 1e30L;
    for (size_t i = 0; i < A308471_cn; ++i) {
        if (A308471_C[i].r < best) best = A308471_C[i].r;
        A308471_Pm[i] = best;
    }
}

/* min ratio over envelope points certainly below x */
static long double A308471_U(long double x)
{
    long double thr = x * (1.0L - 1e-12L);
    size_t lo = 0, hi = A308471_cn;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A308471_C[mid].v < thr) lo = mid + 1; else hi = mid;
    }
    if (lo == 0) return 1e30L;
    return A308471_Pm[lo - 1];
}

static void A308471_store(seq_t m, seq_t S, long double r)
{
    if (A308471_vn == A308471_vcap) {
        size_t nc = A308471_vcap ? A308471_vcap * 2 : 1024;
        seq_t *nm = mem_new(seq_t, nc);
        seq_t *ns = mem_new(seq_t, nc);
        long double *nr = (long double *)malloc(nc * sizeof(long double));
        for (size_t i = 0; i < A308471_vn; ++i) {
            nm[i] = A308471_Vm[i];
            ns[i] = A308471_VS[i];
            nr[i] = A308471_Vr[i];
        }
        if (A308471_Vm) mem_free(A308471_Vm);
        if (A308471_VS) mem_free(A308471_VS);
        free(A308471_Vr);
        A308471_Vm = nm; A308471_VS = ns; A308471_Vr = nr;
        A308471_vcap = nc;
    }
    A308471_Vm[A308471_vn] = m;
    A308471_VS[A308471_vn] = S;
    A308471_Vr[A308471_vn] = r;
    A308471_vn++;
}

static bool A308471_viable(int k, seq_t m, long double mf, long double G, seq_t L)
{
    seq_t mq = m;
    long double mqf = mf, lb = G;
    for (int j = 0;; ++j) {
        if (lb < A308471_U(mqf) * (1.0L + 1e-12L)) return true;
        if (k + j >= A308471_np) return false;
        int q = A308471_pr[k + j];
        if (mq > L / (seq_t)q) return false;
        mq = mq * (seq_t)q;
        mqf *= (long double)q;
        lb *= (long double)q / ((long double)q + 1.0L);
    }
}

static void A308471_dfs(int k, int maxe, seq_t m, long double mf, long double G,
                        seq_t S, seq_t L)
{
    if (!A308471_viable(k, m, mf, G, L)) return;
    long double r = A308471_ratio(G, mf);
    if (r < A308471_U(mf) * (1.0L + 1e-12L)) A308471_store(m, S, r);
    if (k >= A308471_np) return;
    int p = A308471_pr[k];
    seq_t mm = m;
    long double mmf = mf;
    seq_t pw = (seq_t)p;
    seq_t pp = (seq_t)(p * p);
    for (int e = 1; e <= maxe; ++e) {
        if (mm > L / (seq_t)p) break;
        mm = mm * (seq_t)p;
        mmf *= (long double)p;
        seq_t S2 = S;
        if (A308471_big) {
            pw = pw * pp;
            S2 = S * ((pw + 1) / (seq_t)(p + 1));
        }
        A308471_dfs(k + 1, e, mm, mmf, G * A308471_g(p, e), S2, L);
    }
}

static int A308471_icmp(const void *a, const void *b)
{
    size_t x = *(const size_t *)a, y = *(const size_t *)b;
    if (A308471_Vm[x] < A308471_Vm[y]) return -1;
    if (A308471_Vm[y] < A308471_Vm[x]) return 1;
    return 0;
}

static void A308471_build(void)
{
    seq_t L = A308471_L;
    A308471_buildC(A308471_Lf);
    A308471_vn = 0;
    A308471_dfs(0, 100000, (seq_t)1, 1.0L, 1.0L, (seq_t)1, L);

    size_t *ix = (size_t *)malloc((A308471_vn + 1) * sizeof(size_t));
    for (size_t i = 0; i < A308471_vn; ++i) ix[i] = i;
    qsort(ix, A308471_vn, sizeof(size_t), A308471_icmp);
    if (A308471_recs) mem_free(A308471_recs);
    A308471_recs = mem_new(seq_t, A308471_vn + 1);
    A308471_recn = 0;
    size_t b = 0;
    for (size_t k = 0; k < A308471_vn; ++k) {
        size_t i = ix[k];
        bool rec;
        if (k == 0) rec = true;
        else {
            long double ri = A308471_Vr[i], rb = A308471_Vr[b];
            if (ri < rb * (1.0L - 1e-15L)) rec = true;
            else if (ri > rb * (1.0L + 1e-15L)) rec = false;
            else if (A308471_big) {
                seq_t mi = A308471_Vm[i], mb = A308471_Vm[b];
                seq_t Di = mi * mi - mi + 1, Db = mb * mb - mb + 1;
                rec = (A308471_VS[i] * Db < A308471_VS[b] * Di);
            } else rec = false;
        }
        if (rec) {
            b = i;
            A308471_recs[A308471_recn++] = A308471_Vm[i];
        }
    }
    free(ix);
}

/* multiply L by 10^k, saturating at max for fixed-width seq_t */
static void A308471_grow(int k)
{
    for (int i = 0; i < k; ++i) {
        if (!A308471_big && A308471_L > A308471_mx / (seq_t)10) {
            A308471_L = A308471_mx;
            long double f = 1.0L;
            for (int j = 0; j < A308471_bits; ++j) f *= 2.0L;
            A308471_Lf = f;
            return;
        }
        A308471_L = A308471_L * (seq_t)10;
        A308471_Lf *= 10.0L;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A308471_init();
    if (!A308471_haveL) {
        A308471_L = (seq_t)1;
        A308471_Lf = 1.0L;
        A308471_grow(6);
        A308471_haveL = true;
        A308471_build();
    }
    while ((idx_t)A308471_recn < n) {
        if (!A308471_big && A308471_L == A308471_mx) return 0;
        A308471_grow(3);
        A308471_build();
    }
    return A308471_recs[n - 1];
}
