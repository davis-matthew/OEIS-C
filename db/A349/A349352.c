/*
 * A349352  Sum of A006368, "the amusical permutation", and its Dirichlet
 *          inverse.
 * https://oeis.org/A349352
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A006368(n) + A349351(n), where A349351 is the Dirichlet
 *            inverse g of f = A006368: g(1) = 1, g(n) = -Sum_{d|n, d>1}
 *            f(d)*g(n/d); computed over the divisors of n
 * Range:     i8 n <= 57, i16 n <= 9107, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A006368_a(idx_t n) {
    if ((n & 1) == 0) {
        return ((seq_t)n * 3) / 2;
    } else {
        return ((seq_t)n * 3 + 2) / 4;
    }
}

static size_t A349352_find(const idx_t *d, size_t cnt, idx_t v) {
    size_t lo = 0, hi = cnt;
    while (lo + 1 < hi) {
        size_t mid = (lo + hi) / 2;
        if (d[mid] <= v) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n) {
    size_t cap = 2, c = 0;
    idx_t i;
    for (i = 1; i <= n / i; i++) cap += 2;
    idx_t *divs = (idx_t *)malloc(cap * sizeof(idx_t));
    idx_t *hi = (idx_t *)malloc(cap * sizeof(idx_t));
    size_t nh = 0;
    for (i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            divs[c++] = i;
            if (i != n / i) hi[nh++] = n / i;
        }
    }
    while (nh > 0) divs[c++] = hi[--nh];
    free(hi);

    seq_t *g = mem_new(seq_t, c);
    seq_t *fv = mem_new(seq_t, c);
    size_t x, y;
    for (x = 0; x < c; x++) fv[x] = A006368_a(divs[x]);
    g[0] = 1;
    for (x = 1; x < c; x++) {
        seq_t sum = 0;
        for (y = 1; y <= x; y++) {
            if (divs[x] % divs[y] == 0) {
                size_t k = A349352_find(divs, c, divs[x] / divs[y]);
                sum += fv[y] * g[k];
            }
        }
        g[x] = -sum;
    }
    seq_t res = fv[c - 1] + g[c - 1];
    mem_free(g);
    mem_free(fv);
    free(divs);
    return res;
}
