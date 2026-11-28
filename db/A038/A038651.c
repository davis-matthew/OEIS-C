/*
 * A038651  Gaps of 6 in sequence A038593 (lower terms).
 * https://oeis.org/A038651
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that k and k+6 are consecutive terms of
 *            A038593 (differences of positive cubes with 1, 2 or 3
 *            representations). Computed by a sieve-like enumeration of cube
 *            differences up to a doubling limit
 * Range:     u8 none, u16 none, u32 n <= 150, u64 n <= 150, u128 n <= 150,
 *            big any n
 * Validated: full, pass, 150 terms through n = 150 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038651_cmp(const void *x, const void *y)
{
    const seq_t *p = (const seq_t *)x;
    const seq_t *q = (const seq_t *)y;
    if (*p < *q) return -1;
    if (*p > *q) return 1;
    return 0;
}

static seq_t *A038651_res = NULL;
static size_t A038651_cnt = 0;
static seq_t A038651_limit = 0;

static void A038651_build(seq_t L)
{
    size_t total = 0;
    seq_t b, a;
    for (b = 1;; ++b) {
        seq_t b3 = b * b * b;
        a = b + 1;
        if (a * a * a - b3 > L) break;
        for (; a * a * a - b3 <= L; ++a) total++;
    }
    seq_t *d = mem_new(seq_t, total + 1);
    size_t k = 0;
    for (b = 1;; ++b) {
        seq_t b3 = b * b * b;
        a = b + 1;
        if (a * a * a - b3 > L) break;
        for (; a * a * a - b3 <= L; ++a) d[k++] = a * a * a - b3;
    }
    mem_qsort(d, total, sizeof(seq_t), A038651_cmp);
    seq_t *v = mem_new(seq_t, total + 1);
    size_t vc = 0;
    for (size_t i = 0; i < total;) {
        size_t j = i + 1;
        while (j < total && d[j] == d[i]) ++j;
        if (j - i <= 3) v[vc++] = d[i];
        i = j;
    }
    mem_free(d);
    if (A038651_res) mem_free(A038651_res);
    A038651_res = mem_new(seq_t, vc + 1);
    A038651_cnt = 0;
    for (size_t i = 0; i + 1 < vc; ++i) {
        if (v[i + 1] - v[i] == 6) A038651_res[A038651_cnt++] = v[i];
    }
    mem_free(v);
    A038651_limit = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038651_limit == 0) A038651_build((seq_t)1 << 20);
    while ((idx_t)A038651_cnt < n) A038651_build(A038651_limit * 2);
    return A038651_res[n - 1];
}
