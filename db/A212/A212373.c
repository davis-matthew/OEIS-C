/*
 * A212373  Numbers k such that A001065(x)*x = k has at least two solutions,
 *          where x is an abundant number.
 * https://oeis.org/A212373
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (increasing) with at least two abundant x such
 *            that A001065(x)*x = k; computed by sieve of A001065 up to X,
 *            sorting products x*A001065(x), duplicates complete for k <= X^2
 *            (doubling X)
 * Range:     u8 none, u16 none, u32 n <= 7, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A212373_cmp(const void *p, const void *q) {
    uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
    return (x > y) - (x < y);
}

static uint64_t *A212373_terms = 0;
static size_t A212373_cnt = 0;

static void A212373_build(uint64_t X) {
    uint64_t *s = (uint64_t *)calloc((size_t)X + 1, sizeof(uint64_t));
    for (uint64_t i = 1; i <= X / 2; i++)
        for (uint64_t j = 2 * i; j <= X; j += i)
            s[j] += i;
    size_t m = 0;
    for (uint64_t x = 1; x <= X; x++)
        if (s[x] > x) m++;
    uint64_t *p = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    size_t c = 0;
    for (uint64_t x = 1; x <= X; x++)
        if (s[x] > x) p[c++] = x * s[x];
    free(s);
    qsort(p, c, sizeof(uint64_t), A212373_cmp);
    uint64_t lim = X * X;
    uint64_t *t = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
    size_t tc = 0;
    size_t i = 0;
    while (i < c) {
        size_t j = i + 1;
        while (j < c && p[j] == p[i]) j++;
        if (j - i >= 2 && p[i] <= lim) t[tc++] = p[i];
        i = j;
    }
    free(p);
    free(A212373_terms);
    A212373_terms = t;
    A212373_cnt = tc;
}

seq_t a(idx_t n) {
    static uint64_t X = 0;
    if (X == 0) {
        X = 1 << 16;
        A212373_build(X);
    }
    while ((idx_t)A212373_cnt < n && X < ((uint64_t)1 << 31)) {
        X *= 2;
        A212373_build(X);
    }
    if (n < 1 || (idx_t)A212373_cnt < n) return (seq_t)0;
    return (seq_t)A212373_terms[n - 1];
}
