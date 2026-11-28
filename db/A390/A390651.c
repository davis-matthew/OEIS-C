/*
 * A390651  Numerators of the convergents given by treating A084580 as
 *          continued fraction coefficients after the leading 0.
 * https://oeis.org/A390651
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = c(n)*a(n-1) + a(n-2), a(0)=0, a(1)=1, where
 *            c(i)=A084580(i) (greedy Gauss-Kuzmin sampling: choose k
 *            minimising (count(k)+1)/GK(k), ties to smaller k)
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 30, u64 n <= 55, u128 n <= 101,
 *            big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint32_t *A390651_c = NULL;   /* A084580 terms, 1-based */
static size_t A390651_clen = 0, A390651_ccap = 0;
static uint32_t *A390651_cnt = NULL;
static double *A390651_pr = NULL;
static size_t A390651_K = 0;

static seq_t *A390651_pv = NULL;     /* convergent numerators */
static size_t A390651_plen = 0, A390651_pcap = 0;

static void A390651_ensure_terms(size_t m)
{
    if (A390651_clen >= m) return;
    if (A390651_ccap < m + 1) {
        size_t nc = 2 * m + 16;
        A390651_c = (uint32_t *)realloc(A390651_c, nc * sizeof(uint32_t));
        A390651_ccap = nc;
    }
    size_t K = 2 * m + 16;
    if (K > A390651_K) {
        A390651_cnt = (uint32_t *)realloc(A390651_cnt, (K + 1) * sizeof(uint32_t));
        A390651_pr = (double *)realloc(A390651_pr, (K + 1) * sizeof(double));
        for (size_t k = A390651_K + 1; k <= K; ++k) {
            A390651_cnt[k] = 0;
            A390651_pr[k] = log1p(1.0 / ((double)k * ((double)k + 2.0))) / log(2.0);
        }
        A390651_K = K;
    }
    while (A390651_clen < m) {
        size_t bk = 1;
        double br = (A390651_cnt[1] + 1.0) / A390651_pr[1];
        for (size_t k = 2; k <= A390651_K; ++k) {
            double r = (A390651_cnt[k] + 1.0) / A390651_pr[k];
            if (r < br) { br = r; bk = k; }
        }
        A390651_clen++;
        A390651_c[A390651_clen] = (uint32_t)bk;
        A390651_cnt[bk]++;
    }
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    if (A390651_plen == 0) {
        A390651_pcap = 16;
        A390651_pv = mem_resize(seq_t, A390651_pv, A390651_pcap);
        A390651_pv[0] = 0;
        A390651_pv[1] = 1;
        A390651_plen = 2;
    }
    if (m < A390651_plen) return A390651_pv[m];
    A390651_ensure_terms(m);
    if (A390651_pcap < m + 1) {
        size_t nc = 2 * m + 16;
        A390651_pv = mem_resize(seq_t, A390651_pv, nc);
        A390651_pcap = nc;
    }
    while (A390651_plen <= m) {
        size_t i = A390651_plen;
        A390651_pv[i] = (seq_t)A390651_c[i] * A390651_pv[i - 1] + A390651_pv[i - 2];
        A390651_plen++;
    }
    return A390651_pv[m];
}
