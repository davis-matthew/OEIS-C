/*
 * A026361  a(n) = sum of the numbers between the two n's in A026358.
 * https://oeis.org/A026361
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of A026358(k) for m<k<p, where
 *            A026358(m)=A026358(p)=n are the two occurrences of n; computed
 *            by generating A026358 (each first occurrence at m schedules its
 *            repeat at position n+2m-2, else least unused positive integer)
 * Range:     u8 n <= 9, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A026361_sq = NULL;   /* sequence values, 1-based */
static seq_t *A026361_sch = NULL;  /* scheduled value at position, 0 = none */
static size_t *A026361_fp = NULL;  /* first position of value */
static size_t *A026361_sp = NULL;  /* second position of value */
static size_t A026361_cap = 0, A026361_scap = 0, A026361_len = 0, A026361_nm = 1;

static void A026361_grow(size_t need)
{
    size_t nc = A026361_cap ? A026361_cap : 64;
    while (nc < need + 2) nc *= 2;
    if (nc == A026361_cap) return;
    size_t ns = 4 * nc + 8;
    seq_t *nsq = mem_new(seq_t, nc);
    seq_t *nsch = mem_new(seq_t, ns);
    size_t *nfp = (size_t *)malloc(nc * sizeof(size_t));
    size_t *nsp = (size_t *)malloc(nc * sizeof(size_t));
    for (size_t i = 0; i < nc; i++) { nfp[i] = 0; nsp[i] = 0; }
    for (size_t i = 0; i < A026361_cap; i++) {
        nsq[i] = A026361_sq[i];
        nfp[i] = A026361_fp[i];
        nsp[i] = A026361_sp[i];
    }
    for (size_t i = 0; i < A026361_scap; i++) nsch[i] = A026361_sch[i];
    if (A026361_sq) {
        mem_free(A026361_sq);
        mem_free(A026361_sch);
        free(A026361_fp);
        free(A026361_sp);
    }
    A026361_sq = nsq; A026361_sch = nsch; A026361_fp = nfp; A026361_sp = nsp;
    A026361_cap = nc; A026361_scap = ns;
}

static void A026361_step(void)
{
    size_t i = A026361_len + 1;
    A026361_grow(i + 2);
    seq_t v = A026361_sch[i];
    size_t vi;
    if (v != 0) {
        vi = (size_t)(long long)v;
        A026361_sp[vi] = i;
    } else {
        vi = A026361_nm;
        v = (seq_t)vi;
        A026361_fp[vi] = i;
        if (i > 1) {
            size_t p = vi + 2 * i - 2;
            if (p < A026361_scap && A026361_sch[p] == 0)
                A026361_sch[p] = v;
        }
        while (A026361_nm < A026361_cap && A026361_fp[A026361_nm] != 0)
            A026361_nm++;
    }
    A026361_sq[i] = v;
    A026361_len = i;
}

seq_t a(idx_t n)
{
    size_t k = (size_t)n;
    A026361_grow(k + 2);
    while (A026361_sp[k] == 0) {
        A026361_step();
        if (k >= A026361_cap) A026361_grow(k + 2);
    }
    size_t m = A026361_fp[k], p = A026361_sp[k];
    seq_t s = 0;
    for (size_t i = m + 1; i < p; i++) s += A026361_sq[i];
    return s;
}
