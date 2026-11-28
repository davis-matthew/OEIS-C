/*
 * A317936  Numerators of sequence whose Dirichlet convolution with itself
 *          yields A100995 + A063524, that is, the characteristic function of
 *          A000961 (prime powers).
 * https://oeis.org/A317936
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = numerator of f(n), f(1) = 1, f(n) = (1/2)*(A100995(n) -
 *            Sum_{d|n, 1<d<n} f(d)*f(n/d)); computed exactly as h(n) =
 *            f(n)*4^bigomega(n) over the divisors of n
 * Range:     i8 n <= 7, i16 n <= 255, i32 n <= 32767, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A317936_fac(idx_t n, int *om, int *dist)
{
    int o = 0, ds = 0;
    for (idx_t p = 2; p <= n / p; p++) {
        if (n % p == 0) {
            ds++;
            while (n % p == 0) { n /= p; o++; }
        }
    }
    if (n > 1) { ds++; o++; }
    *om = o;
    *dist = ds;
}

static int A317936_cmp(const void *x, const void *y)
{
    idx_t a = *(const idx_t *)x, b = *(const idx_t *)y;
    return (a > b) - (a < b);
}

static size_t A317936_find(const idx_t *v, size_t cnt, idx_t key)
{
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (v[mid] < key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 1;
    size_t cap = 16, cnt = 0;
    idx_t *divs = (idx_t *)malloc(cap * sizeof(idx_t));
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            if (cnt + 2 > cap) { cap *= 2; divs = (idx_t *)realloc(divs, cap * sizeof(idx_t)); }
            divs[cnt++] = i;
            if (i != n / i) divs[cnt++] = n / i;
        }
    }
    qsort(divs, cnt, sizeof(idx_t), A317936_cmp);

    seq_t *h = mem_new(seq_t, cnt);
    int *om = (int *)malloc(cnt * sizeof(int));
    for (size_t i = 0; i < cnt; i++) {
        int o, ds;
        A317936_fac(divs[i], &o, &ds);
        om[i] = o;
        if (i == 0) { h[0] = 1; continue; }
        seq_t s = 0;
        for (size_t j = 1; j < i; j++) {
            if (divs[i] % divs[j] == 0) {
                size_t k = A317936_find(divs, cnt, divs[i] / divs[j]);
                s += h[j] * h[k];
            }
        }
        seq_t g = (ds == 1) ? (seq_t)o : (seq_t)0;
        seq_t t = g * (((seq_t)1) << (2 * o)) - s;
        h[i] = t / 2;
    }
    seq_t r = h[cnt - 1];
    int e = 2 * om[cnt - 1];
    int v = 0;
    while (v < e && r != 0 && r % 2 == 0) { r /= 2; v++; }
    if (r == 0) r = 0;
    mem_free(h);
    free(om);
    free(divs);
    return r;
}
