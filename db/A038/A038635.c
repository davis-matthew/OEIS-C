/*
 * A038635  Numbers k such that k-th and (k+1)-st term of A038593 differ by 4.
 * https://oeis.org/A038635
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A038593(k+1) - A038593(k) = 4; computed by
 *            generating all positive-cube differences up to a doubling bound,
 *            keeping those with at most 3 representations, and scanning for
 *            gaps of 4
 * Range:     u8 n <= 2, u16 n <= 21, u32 n <= 136, u64 n <= 136,
 *            u128 n <= 136, big any n
 * Validated: full, pass, 136 terms through n = 136 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A038635_ks = NULL;
static size_t A038635_cnt = 0;
static uint64_t A038635_dmax = 0;

static int A038635_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q);
}

static void A038635_build(uint64_t dmax)
{
    size_t cap = 1024, n = 0;
    uint64_t *v = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t d = 1;; d++) {
        uint64_t t = (d + 1) * (d + 1) * (d + 1) - 1;
        if (t > dmax) break;
        for (uint64_t b = 1;; b++) {
            uint64_t c = b + d;
            uint64_t diff = c * c * c - b * b * b;
            if (diff > dmax) break;
            if (n == cap) {
                cap *= 2;
                v = (uint64_t *)realloc(v, cap * sizeof(uint64_t));
            }
            v[n++] = diff;
        }
    }
    qsort(v, n, sizeof(uint64_t), A038635_cmp);

    /* keep distinct values with at most 3 representations */
    size_t m = 0;
    for (size_t i = 0; i < n;) {
        size_t j = i + 1;
        while (j < n && v[j] == v[i]) j++;
        if (j - i <= 3) v[m++] = v[i];
        i = j;
    }

    free(A038635_ks);
    A038635_ks = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    A038635_cnt = 0;
    for (size_t i = 0; i + 1 < m; i++) {
        if (v[i + 1] - v[i] == 4) A038635_ks[A038635_cnt++] = (uint64_t)(i + 1);
    }
    free(v);
    A038635_dmax = dmax;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038635_dmax == 0) A038635_build(40000000ULL);
    while (A038635_cnt < n) {
        uint64_t nd = A038635_dmax * 2;
        if (nd > 4000000000000ULL) break;
        A038635_build(nd);
    }
    if (n > A038635_cnt) return 0;
    return (seq_t)A038635_ks[n - 1];
}
