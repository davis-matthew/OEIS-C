/*
 * A038658  Gaps of 9 in sequence A038593 (upper terms).
 * https://oeis.org/A038658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k in A038593 such that k - (previous term of
 *            A038593) = 9. Computed by search: enumerate all differences
 *            a^3-b^3 up to a complete bound, keep those with 1..3
 *            representations, sort, take upper ends of gaps of 9
 * Range:     u8 none, u16 none, u32 n <= 500, u64 n <= 500, u128 n <= 500,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038658_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static seq_t *A038658_up = NULL;
static idx_t A038658_cnt = 0;
static idx_t A038658_A = 0;

static void A038658_build(idx_t A)
{
    seq_t L = (seq_t)3 * (seq_t)A * (seq_t)A;
    idx_t total = 0;
    for (idx_t a = 2; a <= A; ++a) {
        seq_t a3 = (seq_t)a * a * a;
        for (idx_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - (seq_t)b * b * b;
            if (d > L) break;
            ++total;
        }
    }
    seq_t *diffs = mem_new(seq_t, total + 1);
    idx_t k = 0;
    for (idx_t a = 2; a <= A; ++a) {
        seq_t a3 = (seq_t)a * a * a;
        for (idx_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - (seq_t)b * b * b;
            if (d > L) break;
            diffs[k++] = d;
        }
    }
    mem_qsort(diffs, (size_t)total, sizeof(seq_t), A038658_cmp);

    seq_t *vals = mem_new(seq_t, total + 1);
    idx_t vc = 0;
    for (idx_t i = 0; i < total; ) {
        idx_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) vals[vc++] = diffs[i];
        i = j;
    }
    mem_free(diffs);

    seq_t *ups = mem_new(seq_t, vc + 1);
    idx_t uc = 0;
    for (idx_t i = 1; i < vc; ++i) {
        if (vals[i] - vals[i - 1] == 9) ups[uc++] = vals[i];
    }
    mem_free(vals);

    if (A038658_up) mem_free(A038658_up);
    A038658_up = ups;
    A038658_cnt = uc;
    A038658_A = A;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038658_A == 0) A038658_build(1000);
    while (A038658_cnt < n) A038658_build(A038658_A * 2);
    return A038658_up[n - 1];
}
