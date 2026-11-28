/*
 * A126097  Records in A018892.
 * https://oeis.org/A126097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (tau(m^2)+1)/2 where m is the n-th record position of
 *            A018892 (tau(m^2) strictly exceeds all earlier values); computed
 *            by a Pareto-frontier DP over primes on (log m, prod(2e+1))
 * Range:     u8 n <= 16, u16 n <= 60, u32 n <= 219, u64 n <= 582,
 *            u128 n <= 582, big any n
 * Validated: full, pass, 582 terms through n = 582 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/mem.h"

static const long double *R126097_lg;
static const seq_t *R126097_f;

static int R126097_cmp(const void *x, const void *y)
{
    size_t i = *(const size_t *)x, j = *(const size_t *)y;
    if (R126097_lg[i] < R126097_lg[j]) return -1;
    if (R126097_lg[i] > R126097_lg[j]) return 1;
    if (R126097_f[i] > R126097_f[j]) return -1;
    if (R126097_f[i] < R126097_f[j]) return 1;
    return 0;
}

static seq_t *R126097_res = NULL;
static size_t R126097_cnt = 0;

static void R126097_compute(long double L)
{
    long double *cl = mem_new(long double, 1);
    seq_t *cf = mem_new(seq_t, 1);
    size_t cn = 1;
    cl[0] = 0.0L;
    cf[0] = 1;
    long double sum = 0.0L;
    for (unsigned long p = 2;; ++p) {
        bool pr = true;
        for (unsigned long d = 2; d * d <= p; ++d)
            if (p % d == 0) { pr = false; break; }
        if (!pr) continue;
        long double lp = logl((long double)p);
        if (sum + lp > L) break;
        sum += lp;
        long double lim = L + 1e-9L;
        size_t total = 0;
        for (size_t i = 0; i < cn; ++i)
            for (unsigned e = 0; cl[i] + e * lp <= lim; ++e) ++total;
        long double *nl = mem_new(long double, total);
        seq_t *nf = mem_new(seq_t, total);
        size_t *idx = (size_t *)malloc(total * sizeof(size_t));
        size_t k = 0;
        for (size_t i = 0; i < cn; ++i)
            for (unsigned e = 0; cl[i] + e * lp <= lim; ++e) {
                nl[k] = cl[i] + e * lp;
                nf[k] = cf[i] * (seq_t)(2 * e + 1);
                idx[k] = k;
                ++k;
            }
        R126097_lg = nl;
        R126097_f = nf;
        qsort(idx, total, sizeof(size_t), R126097_cmp);
        mem_free(cl);
        mem_free(cf);
        cl = mem_new(long double, total);
        cf = mem_new(seq_t, total);
        size_t m = 0;
        for (size_t t = 0; t < total; ++t) {
            size_t i = idx[t];
            if (m == 0 || nf[i] > cf[m - 1]) {
                cl[m] = nl[i];
                cf[m] = nf[i];
                ++m;
            }
        }
        cn = m;
        free(idx);
        mem_free(nl);
        mem_free(nf);
    }
    if (R126097_res) mem_free(R126097_res);
    R126097_res = mem_new(seq_t, cn);
    for (size_t i = 0; i < cn; ++i) R126097_res[i] = (cf[i] + 1) / 2;
    R126097_cnt = cn;
    mem_free(cl);
    mem_free(cf);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > R126097_cnt) {
        long double L = 60.0L;
        for (;;) {
            R126097_compute(L);
            if (R126097_cnt >= (size_t)n) break;
            L *= 1.5L;
        }
    }
    return R126097_res[(size_t)(n - 1)];
}
