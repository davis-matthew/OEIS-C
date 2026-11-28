/*
 * A038657  Gaps of 9 in sequence A038593 (lower terms).
 * https://oeis.org/A038657
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term t of A038593 (differences of positive cubes
 *            occurring in 1, 2 or 3 ways) such that t+9 is the next term of
 *            A038593. Computed by a sieve of all cube differences up to a
 *            doubling limit
 * Range:     u8 none, u16 n <= 21, u32 n <= 500, u64 n <= 500, u128 n <= 500,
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

static int A038657_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static seq_t *A038657_lows = NULL;
static size_t A038657_cnt = 0;
static idx_t A038657_D = 0;

static void A038657_build(idx_t D)
{
    idx_t A = 2;
    while ((seq_t)3 * A * A - (seq_t)3 * A + 1 <= (seq_t)D) A++;
    size_t cap = (size_t)A * (size_t)(A - 1) / 2 + 1;
    seq_t *diffs = mem_new(seq_t, cap);
    size_t m = 0;
    for (idx_t a = 2; a <= A; ++a) {
        seq_t a3 = (seq_t)a * a * a;
        for (idx_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - (seq_t)b * b * b;
            if (d > (seq_t)D) break;
            diffs[m++] = d;
        }
    }
    mem_qsort(diffs, m, sizeof(seq_t), A038657_cmp);
    /* keep distinct values with at most 3 representations, in place */
    size_t v = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) { diffs[v] = diffs[i]; v++; }
        i = j;
    }
    seq_t *lows = mem_new(seq_t, v + 1);
    size_t c = 0;
    for (size_t i = 0; i + 1 < v; ++i) {
        if (diffs[i + 1] == diffs[i] + 9) lows[c++] = diffs[i];
    }
    mem_free(diffs);
    if (A038657_lows) mem_free(A038657_lows);
    A038657_lows = lows;
    A038657_cnt = c;
    A038657_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038657_D == 0) A038657_build(200000);
    while ((idx_t)A038657_cnt < n) A038657_build(A038657_D * 2);
    return A038657_lows[n - 1];
}
