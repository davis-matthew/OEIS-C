/*
 * A038638  Numbers k such that k-th and (k+1)-st term of A038593 differ by 7.
 * https://oeis.org/A038638
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A038593(k+1) - A038593(k) = 7; computed by
 *            generating cube differences (complete below 3A^2+3A+1), keeping
 *            those with 1..3 representations, sorting, and scanning gaps
 * Range:     u8 none, u16 n <= 5, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038638_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static idx_t *A038638_found = NULL;
static idx_t A038638_cnt = 0;
static idx_t A038638_amax = 0;

static void A038638_build(idx_t A)
{
    seq_t L = (seq_t)3 * A * A + (seq_t)3 * A + 1;
    size_t cap = (size_t)A * (size_t)(A - 1) / 2 + 1;
    seq_t *diffs = mem_new(seq_t, cap);
    size_t m = 0;
    for (idx_t a = 2; a <= A; ++a) {
        seq_t a3 = (seq_t)a * a * a;
        for (idx_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - (seq_t)b * b * b;
            if (!(d < L)) break;
            diffs[m++] = d;
        }
    }
    mem_qsort(diffs, m, sizeof(seq_t), A038638_cmp);

    seq_t *vals = mem_new(seq_t, m + 1);
    size_t v = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) vals[v++] = diffs[i];
        i = j;
    }
    mem_free(diffs);

    idx_t *res = mem_new(idx_t, v + 1);
    idx_t c = 0;
    for (size_t i = 0; i + 1 < v; ++i) {
        if (vals[i + 1] - vals[i] == 7) res[c++] = (idx_t)(i + 1);
    }
    mem_free(vals);
    if (A038638_found) mem_free(A038638_found);
    A038638_found = res;
    A038638_cnt = c;
    A038638_amax = A;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038638_amax == 0) A038638_build(256);
    while (A038638_cnt < n) A038638_build(A038638_amax * 2);
    return (seq_t)A038638_found[n - 1];
}
