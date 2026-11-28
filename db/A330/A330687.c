/*
 * A330687  Positions of records in A050377, number of ways to factor n into
 *          "Fermi-Dirac primes" (A050376).
 * https://oeis.org/A330687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. A330687 lists the positions of
 *            records in A050377. A050377 is multiplicative with A050377(p^e)
 *            = f[e], where f[0] = 1 and f[e] = Sum_{k=0..floor(e/2)} f[k].
 *            Every record position is a square with non-increasing exponents
 *            over consecutive primes. The search goes prime by...
 * Range:     u8 n <= 5, u16 n <= 13, u32 n <= 41, u64 n <= 99, u128 n <= 285,
 *            big any n
 * Validated: full, pass, 1004 terms through n = 1004 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include <math.h>
#include "../utils/mem.h"

#define A330687_NP 400

static uint64_t A330687_P[A330687_NP];
static long double A330687_PL[A330687_NP];
static bool A330687_pinit = false;

static seq_t *A330687_rec = NULL;
static size_t A330687_nrec = 0;
static long double A330687_L = 0.0L;

static const long double *A330687_key = NULL;
static const seq_t *A330687_exact = NULL;

static void A330687_init_primes(void)
{
    if (A330687_pinit) return;
    A330687_pinit = true;
    uint64_t c = 2;
    int k = 0;
    while (k < A330687_NP) {
        bool pr = true;
        for (uint64_t d = 2; d * d <= c; ++d) if (c % d == 0) { pr = false; break; }
        if (pr) { A330687_P[k] = c; A330687_PL[k] = logl((long double)c); ++k; }
        ++c;
    }
}

static uint64_t A330687_satmul(uint64_t a, uint64_t b)
{
    if (a == 0 || b == 0) return 0;
    if (b > UINT64_MAX / a) return UINT64_MAX;
    return a * b;
}

static int A330687_cmp_log(const void *x, const void *y)
{
    size_t i = *(const size_t *)x, j = *(const size_t *)y;
    if (A330687_key[i] < A330687_key[j]) return -1;
    if (A330687_key[i] > A330687_key[j]) return 1;
    return (i < j) ? -1 : (i > j ? 1 : 0);
}

static int A330687_cmp_hybrid(const void *x, const void *y)
{
    size_t i = *(const size_t *)x, j = *(const size_t *)y;
    long double d = A330687_key[i] - A330687_key[j];
    if (d < 1e-9L && d > -1e-9L) {
        if (A330687_exact[i] < A330687_exact[j]) return -1;
        if (A330687_exact[j] < A330687_exact[i]) return 1;
        return (i < j) ? -1 : (i > j ? 1 : 0);
    }
    return d < 0 ? -1 : 1;
}

static void A330687_build(long double L)
{
    A330687_init_primes();
    size_t emax = (size_t)(L / A330687_PL[0]) + 4;
    uint64_t *f = (uint64_t *)malloc((emax + 1) * sizeof(uint64_t));
    f[0] = 1;
    {
        uint64_t pref = 1;
        size_t upto = 0;
        for (size_t e = 1; e <= emax; ++e) {
            size_t lim = e >> 1;
            while (upto < lim) {
                ++upto;
                pref = (pref > UINT64_MAX - f[upto]) ? UINT64_MAX : pref + f[upto];
            }
            f[e] = pref;
        }
    }

    size_t *spar[A330687_NP];
    int *sexp[A330687_NP];
    int ns = 0;

    size_t cn = 1;
    long double *cl = (long double *)malloc(sizeof(long double));
    uint64_t *cv = (uint64_t *)malloc(sizeof(uint64_t));
    int *ce = (int *)malloc(sizeof(int));
    cl[0] = 0.0L; cv[0] = 1; ce[0] = INT_MAX;

    long double sumlog = 0.0L;
    for (int i = 0; i < A330687_NP; ++i) {
        long double lp = A330687_PL[i];
        sumlog += lp;
        if (2.0L * sumlog > L + 1e-9L) break;

        size_t tot = 0;
        for (size_t k = 0; k < cn; ++k) {
            int e = 0;
            long double l = cl[k];
            while (e <= ce[k] && l <= L + 1e-12L) { ++tot; e += 2; l += 2.0L * lp; }
        }
        long double *nl = (long double *)malloc(tot * sizeof(long double));
        uint64_t *nv = (uint64_t *)malloc(tot * sizeof(uint64_t));
        int *ne = (int *)malloc(tot * sizeof(int));
        size_t *np = (size_t *)malloc(tot * sizeof(size_t));
        size_t t = 0;
        for (size_t k = 0; k < cn; ++k) {
            int e = 0;
            long double l = cl[k];
            while (e <= ce[k] && l <= L + 1e-12L) {
                nl[t] = l;
                nv[t] = A330687_satmul(cv[k], f[e]);
                ne[t] = e;
                np[t] = k;
                ++t;
                e += 2;
                l += 2.0L * lp;
            }
        }
        size_t *ord = (size_t *)malloc((t ? t : 1) * sizeof(size_t));
        for (size_t k = 0; k < t; ++k) ord[k] = k;
        A330687_key = nl;
        qsort(ord, t, sizeof(size_t), A330687_cmp_log);

        bool *keepf = (bool *)malloc((t ? t : 1) * sizeof(bool));
        size_t keep = 0, j = 0;
        uint64_t maxv = 0;
        for (size_t q = 0; q < t; ++q) {
            size_t id = ord[q];
            while (j < q && nl[ord[j]] < nl[id] - 1e-9L) {
                if (nv[ord[j]] > maxv) maxv = nv[ord[j]];
                ++j;
            }
            keepf[q] = (nv[id] > maxv);
            if (keepf[q]) ++keep;
        }

        long double *kl = (long double *)malloc((keep ? keep : 1) * sizeof(long double));
        uint64_t *kv = (uint64_t *)malloc((keep ? keep : 1) * sizeof(uint64_t));
        int *ke = (int *)malloc((keep ? keep : 1) * sizeof(int));
        size_t *kp = (size_t *)malloc((keep ? keep : 1) * sizeof(size_t));
        size_t w = 0;
        for (size_t q = 0; q < t; ++q) {
            if (!keepf[q]) continue;
            size_t id = ord[q];
            kl[w] = nl[id]; kv[w] = nv[id]; ke[w] = ne[id]; kp[w] = np[id];
            ++w;
        }
        free(keepf); free(ord); free(nl); free(nv); free(ne); free(np);
        free(cl); free(cv); free(ce);
        cl = kl; cv = kv; ce = ke; cn = keep;
        spar[ns] = kp;
        sexp[ns] = (int *)malloc((keep ? keep : 1) * sizeof(int));
        for (size_t q = 0; q < keep; ++q) sexp[ns][q] = ke[q];
        ++ns;
    }

    /* exact reconstruction */
    seq_t *ex = mem_new(seq_t, cn ? cn : 1);
    for (size_t k = 0; k < cn; ++k) {
        seq_t v = 1;
        size_t idx = k;
        for (int s = ns - 1; s >= 0; --s) {
            int e = sexp[s][idx];
            seq_t p = (seq_t)A330687_P[s];
            for (int r = 0; r < e; ++r) v *= p;
            idx = spar[s][idx];
        }
        ex[k] = v;
    }

    size_t *ord = (size_t *)malloc((cn ? cn : 1) * sizeof(size_t));
    for (size_t k = 0; k < cn; ++k) ord[k] = k;
    A330687_key = cl;
    A330687_exact = ex;
    qsort(ord, cn, sizeof(size_t), A330687_cmp_hybrid);

    if (A330687_rec) mem_free(A330687_rec);
    A330687_rec = mem_new(seq_t, cn ? cn : 1);
    size_t nr = 0;
    uint64_t best = 0;
    for (size_t q = 0; q < cn; ++q) {
        size_t id = ord[q];
        if (cl[id] > L - 1e-6L) break;
        if (cv[id] > best) {
            best = cv[id];
            A330687_rec[nr++] = ex[id];
        }
    }
    A330687_nrec = nr;
    A330687_L = L;

    free(ord);
    mem_free(ex);
    for (int s = 0; s < ns; ++s) { free(spar[s]); free(sexp[s]); }
    free(cl); free(cv); free(ce);
    free(f);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A330687_nrec < (size_t)n) {
        long double L = A330687_L > 0 ? A330687_L * 1.5L : 64.0L;
        for (;;) {
            A330687_build(L);
            if (A330687_nrec >= (size_t)n) break;
            L *= 1.5L;
        }
    }
    return A330687_rec[(size_t)n - 1];
}
