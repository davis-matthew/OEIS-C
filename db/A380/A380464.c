/*
 * A380464  Integers k such that A005245(m*k) < A005245(k) for some m.
 * https://oeis.org/A380464
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search -- k is a term iff A005245(m*k) < A005245(k) for some m
 *            >= 2; A005245 is computed by a DP sieve with a 3*log_3(n)
 *            lower-bound prune, and m is bounded by 3^(A005245(k)/3)/k
 * Range:     u8 none, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <math.h>
#include <stdint.h>

#define A380464_INF 1000000
#define A380464_MAXC 512

static int *a380464_t = NULL;
static int *a380464_prod = NULL;
static idx_t a380464_done = 0;
static idx_t a380464_cap = 0;
static int *a380464_bk[A380464_MAXC];
static idx_t a380464_bn[A380464_MAXC];
static idx_t a380464_bc[A380464_MAXC];
static int a380464_maxc = 0;

static uint64_t *a380464_terms = NULL;
static size_t a380464_nterms = 0, a380464_tcap = 0;
static uint64_t a380464_next = 1;

static void a380464_push(int c, int v) {
    if (a380464_bn[c] == a380464_bc[c]) {
        idx_t nc = a380464_bc[c] ? a380464_bc[c] * 2 : 16;
        a380464_bk[c] = (int *)realloc(a380464_bk[c], (size_t)nc * sizeof(int));
        a380464_bc[c] = nc;
    }
    a380464_bk[c][a380464_bn[c]++] = v;
    if (c > a380464_maxc) a380464_maxc = c;
}

static void a380464_grow(idx_t L) {
    idx_t old = a380464_done;
    if (L <= old) return;
    a380464_t = (int *)realloc(a380464_t, (size_t)(L + 1) * sizeof(int));
    a380464_prod = (int *)realloc(a380464_prod, (size_t)(L + 1) * sizeof(int));
    int *t = a380464_t;
    int *prod = a380464_prod;
    for (idx_t i = old + 1; i <= L; i++) prod[i] = A380464_INF;
    if (old == 0) {
        t[0] = 0; t[1] = 1; prod[0] = prod[1] = A380464_INF;
        a380464_push(1, 1);
        old = 1;
    } else {
        for (idx_t n = 2; n <= old; n++) {
            idx_t j0 = old / n + 1;
            if (j0 < 2) j0 = 2;
            idx_t jm = L / n;
            if (jm > n) jm = n;
            for (idx_t j = j0; j <= jm; j++) {
                int c = t[j] + t[n];
                if (c < prod[j * n]) prod[j * n] = c;
            }
        }
    }
    for (idx_t m = old + 1; m <= L; m++) {
        int best = t[m - 1] + 1;
        if (prod[m] < best) best = prod[m];
        idx_t half = m / 2;
        double lbd = 3.0 * log((double)(m - half)) / log(3.0) - 1e-9;
        int lb = (int)ceil(lbd);
        for (int c = 1; c <= a380464_maxc; c++) {
            if (c + lb >= best) break;
            const int *b = a380464_bk[c];
            idx_t cnt = a380464_bn[c];
            for (idx_t i = 0; i < cnt; i++) {
                idx_t a = (idx_t)b[i];
                if (a > half) break;
                int v = c + t[m - a];
                if (v < best) best = v;
            }
        }
        t[m] = best;
        a380464_push(best, (int)m);
        idx_t jm = L / m;
        if (jm > m) jm = m;
        for (idx_t j = 2; j <= jm; j++) {
            int c = t[j] + best;
            if (c < prod[j * m]) prod[j * m] = c;
        }
    }
    a380464_done = L;
    a380464_cap = L;
}

static void a380464_ensure(idx_t L) {
    if (L <= a380464_done) return;
    idx_t nl = a380464_done * 2;
    if (nl < 4096) nl = 4096;
    if (nl < L) nl = L;
    a380464_grow(nl);
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (a380464_nterms < (size_t)n) {
        uint64_t k = a380464_next++;
        a380464_ensure((idx_t)k);
        int ck = a380464_t[k];
        double p = exp((double)ck * log(3.0) / 3.0) / (double)k;
        uint64_t mmax = (uint64_t)p + 1;
        if (mmax < 2) continue;
        a380464_ensure((idx_t)(k * mmax));
        int found = 0;
        for (uint64_t m = 2; m <= mmax; m++) {
            if (a380464_t[k * m] < ck) { found = 1; break; }
        }
        if (found) {
            if (a380464_nterms == a380464_tcap) {
                a380464_tcap = a380464_tcap ? a380464_tcap * 2 : 64;
                a380464_terms = (uint64_t *)realloc(a380464_terms, a380464_tcap * sizeof(uint64_t));
            }
            a380464_terms[a380464_nterms++] = k;
        }
    }
    return (seq_t)a380464_terms[n - 1];
}
