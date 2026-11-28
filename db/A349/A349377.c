/*
 * A349377  Dirichlet convolution of A006369 with the Dirichlet inverse of
 *          A006368, where A006368 is the "amusical permutation", and A006369
 *          is its inverse permutation.
 * https://oeis.org/A349377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} A006369(d) * c(n/d), where c is the Dirichlet
 *            inverse of A006368: c(1)=1, c(n) = -Sum_{d|n, d>1}
 *            A006368(d)*c(n/d)
 * Range:     i8 n <= 127, i16 n <= 9239, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A349377_A006368(idx_t n) {
    if ((n & 1) == 0) {
        return ((seq_t)n * 3) / 2;
    } else {
        return ((seq_t)n * 3 + 2) / 4;
    }
}

static seq_t A349377_A006369(idx_t n) {
    seq_t sn = (seq_t)n;
    idx_t r = n % 3;
    if (r == 0) {
        return sn * 2 / 3;
    } else if (r == 1) {
        return (sn * 4 - 1) / 3;
    } else {
        return (sn * 4 + 1) / 3;
    }
}

static size_t A349377_find(const idx_t *ds, size_t cnt, idx_t v) {
    size_t lo = 0, hi = cnt;
    while (lo + 1 < hi) {
        size_t mid = (lo + hi) / 2;
        if (ds[mid] <= v) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n) {
    idx_t i;
    size_t cnt = 0, k, j, small = 0;
    idx_t *ds;
    seq_t *c;
    seq_t res;

    for (i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            cnt += (i != n / i) ? 2 : 1;
        }
    }
    ds = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    {
        size_t hiPos = cnt;
        for (i = 1; i * i <= n; i++) {
            if (n % i == 0) {
                ds[small++] = i;
                if (i != n / i) {
                    ds[--hiPos] = n / i;
                }
            }
        }
    }

    c = mem_new(seq_t, cnt);
    for (k = 0; k < cnt; k++) {
        if (ds[k] == 1) {
            c[k] = 1;
            continue;
        }
        seq_t s = 0;
        for (j = 1; j <= k; j++) {
            if (ds[k] % ds[j] == 0) {
                size_t q = A349377_find(ds, cnt, ds[k] / ds[j]);
                s += A349377_A006368(ds[j]) * c[q];
            }
        }
        c[k] = -s;
    }

    res = 0;
    for (k = 0; k < cnt; k++) {
        size_t q = A349377_find(ds, cnt, n / ds[k]);
        res += A349377_A006369(ds[k]) * c[q];
    }
    mem_free(c);
    free(ds);
    return res;
}
