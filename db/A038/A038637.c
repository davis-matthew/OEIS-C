/*
 * A038637  Numbers k such that k-th and (k+1)-st term of A038593 differ by 6.
 * https://oeis.org/A038637
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A038593(k+1) - A038593(k) = 6; computed
 *            by generating cube differences (sieve/sort)
 * Range:     u8 none, u16 none, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038637_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static idx_t *A038637_res = NULL;
static size_t A038637_cnt = 0;
static idx_t A038637_amax = 0;

static void A038637_build(idx_t amax)
{
    /* every difference below L is complete: pairs with a>amax give d >= L */
    seq_t L = (seq_t)3 * amax * (amax - 1) + 1;
    size_t total = 0;
    for (idx_t a = 2; a <= amax; ++a) {
        seq_t a3 = (seq_t)a * a * a;
        for (idx_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - (seq_t)b * b * b;
            if (!(d < L)) break;
            ++total;
        }
    }
    seq_t *diffs = mem_new(seq_t, total + 1);
    size_t p = 0;
    for (idx_t a = 2; a <= amax; ++a) {
        seq_t a3 = (seq_t)a * a * a;
        for (idx_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - (seq_t)b * b * b;
            if (!(d < L)) break;
            diffs[p++] = d;
        }
    }
    mem_qsort(diffs, total, sizeof(seq_t), A038637_cmp);

    seq_t *vals = mem_new(seq_t, total + 1);
    size_t vc = 0;
    for (size_t i = 0; i < total; ) {
        size_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) vals[vc++] = diffs[i];
        i = j;
    }
    mem_free(diffs);

    if (A038637_res) mem_free(A038637_res);
    A038637_res = mem_new(idx_t, vc + 1);
    size_t rc = 0;
    for (size_t i = 0; i + 1 < vc; ++i) {
        if (vals[i + 1] - vals[i] == 6) A038637_res[rc++] = (idx_t)(i + 1);
    }
    mem_free(vals);
    A038637_cnt = rc;
    A038637_amax = amax;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038637_amax == 0) A038637_build(300);
    while (A038637_cnt < n) A038637_build(A038637_amax * 2);
    return (seq_t)A038637_res[n - 1];
}
