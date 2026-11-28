/*
 * A038642  Least k such that k-th and (k+1)-st term of A038593 are the first
 *          consecutive pair that differ by n.
 * https://oeis.org/A038642
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A038593(k+1) - A038593(k) = n. Computed
 *            by search: build all cube differences up to a bound D, keep
 *            those with at most 3 representations, sort them and scan for the
 *            first gap n; if no gap is found, double D and rebuild
 * Range:     u8 n <= 12, u16 n <= 534, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A038642_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q) ? 1 : 0;
}

static uint64_t *A038642_v = NULL;
static size_t A038642_cnt = 0;
static uint64_t A038642_D = 0;

static void A038642_build(uint64_t D)
{
    size_t cap = 1024, m = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t b = 1; 3 * b * b + 3 * b + 1 <= D; ++b) {
        uint64_t b3 = b * b * b;
        for (uint64_t a = b + 1; ; ++a) {
            uint64_t df = a * a * a - b3;
            if (df > D) break;
            if (m == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[m++] = df;
        }
    }
    qsort(d, m, sizeof(uint64_t), A038642_cmp);
    size_t w = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && d[j] == d[i]) ++j;
        if (j - i <= 3) d[w++] = d[i];
        i = j;
    }
    if (A038642_v) free(A038642_v);
    A038642_v = d;
    A038642_cnt = w;
    A038642_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038642_D == 0) A038642_build(200000);
    uint64_t target = (uint64_t)n;
    for (;;) {
        for (size_t i = 0; i + 1 < A038642_cnt; ++i) {
            if (A038642_v[i + 1] - A038642_v[i] == target)
                return (seq_t)(i + 1);
        }
        if (A038642_D > ((uint64_t)1 << 50)) return 0;
        A038642_build(A038642_D * 2);
    }
}
