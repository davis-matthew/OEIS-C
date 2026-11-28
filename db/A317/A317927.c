/*
 * A317927  Numerators of rational valued sequence whose Dirichlet convolution
 *          with itself yields A005187.
 * https://oeis.org/A317927
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = numerator of f(n), f(1)=1, f(n) = (1/2)*(A005187(n) -
 *            Sum_{d|n, 1<d<n} f(d)*f(n/d)); f kept as odd_num/2^e
 * Range:     i8 n <= 15, i16 n <= 63, i32 n <= 4095, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A317927_A005187(idx_t n) {
    seq_t result = 0;
    seq_t power = (seq_t)n;
    while (power > 0) {
        result += power;
        power >>= 1;
    }
    return result;
}

static void A317927_add(seq_t *an, int *ae, seq_t bn, int be) {
    while (*ae < be) { *an = *an * 2; (*ae)++; }
    while (be < *ae) { bn = bn * 2; be++; }
    *an = *an + bn;
}

static void A317927_norm(seq_t *x, int *e) {
    if (*x == 0) { *e = 0; return; }
    while (*e > 0 && (*x % 2) == 0) { *x = *x / 2; (*e)--; }
}

static int A317927_find(const idx_t *d, int m, idx_t v) {
    int lo = 0, hi = m - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (d[mid] == v) return mid;
        if (d[mid] < v) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

static int A317927_cmp(const void *x, const void *y) {
    idx_t a = *(const idx_t *)x, b = *(const idx_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

seq_t a(idx_t n) {
    if (n <= 1) return 1;
    size_t cap = 64, m = 0;
    idx_t *d = (idx_t *)malloc(cap * sizeof(idx_t));
    for (idx_t i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            if (m + 2 > cap) { cap *= 2; d = (idx_t *)realloc(d, cap * sizeof(idx_t)); }
            d[m++] = i;
            if (i != n / i) d[m++] = n / i;
        }
    }
    qsort(d, m, sizeof(idx_t), A317927_cmp);
    seq_t *fn = mem_new(seq_t, m);
    int *fe = (int *)calloc(m, sizeof(int));
    for (size_t i = 0; i < m; i++) {
        idx_t D = d[i];
        if (D == 1) { fn[i] = 1; fe[i] = 0; continue; }
        seq_t sn = 0; int se = 0;
        for (size_t j = 1; j < i; j++) {
            if (D % d[j] != 0) continue;
            int k = A317927_find(d, (int)m, D / d[j]);
            seq_t pn = fn[j] * fn[k];
            int pe = fe[j] + fe[k];
            A317927_add(&sn, &se, pn, pe);
        }
        seq_t vn = A317927_A005187(D);
        int ve = 0;
        A317927_add(&vn, &ve, -sn, se);
        ve += 1;
        A317927_norm(&vn, &ve);
        fn[i] = vn; fe[i] = ve;
    }
    seq_t res = fn[m - 1];
    mem_free(fn);
    free(fe);
    free(d);
    return res;
}
