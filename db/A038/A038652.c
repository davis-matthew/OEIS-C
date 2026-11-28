/*
 * A038652  Gaps of 6 in sequence A038593 (upper terms).
 * https://oeis.org/A038652
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = upper term of the n-th pair of consecutive terms of
 *            A038593 that differ by 6. Computed by sieve: enumerate all cube
 *            differences up to a limit D, keep those with at most 3
 *            representations, then scan for gaps of 6; D grows until n gaps
 *            exist
 * Range:     u8 none, u16 n <= 8, u32 n <= 150, u64 n <= 150, u128 n <= 150,
 *            big any n
 * Validated: full, pass, 150 terms through n = 150 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static int A038652_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static seq_t *A038652_res = NULL;
static size_t A038652_cnt = 0;
static seq_t A038652_D = 0;

static void A038652_build(seq_t D)
{
    size_t total = 0;
    for (int pass = 0; pass < 2; ++pass) { /* pass 0 counts */ }
    /* count pairs with difference <= D */
    for (seq_t b = 1; ; ++b) {
        seq_t b3 = b * b * b;
        seq_t first = (b + 1) * (b + 1) * (b + 1) - b3;
        if (first > D) break;
        for (seq_t a = b + 1; ; ++a) {
            seq_t d = a * a * a - b3;
            if (d > D) break;
            ++total;
        }
    }
    seq_t *diffs = mem_new(seq_t, total ? total : 1);
    size_t k = 0;
    for (seq_t b = 1; ; ++b) {
        seq_t b3 = b * b * b;
        seq_t first = (b + 1) * (b + 1) * (b + 1) - b3;
        if (first > D) break;
        for (seq_t a = b + 1; ; ++a) {
            seq_t d = a * a * a - b3;
            if (d > D) break;
            diffs[k++] = d;
        }
    }
    mem_qsort(diffs, total, sizeof(seq_t), A038652_cmp);

    seq_t *valid = mem_new(seq_t, total ? total : 1);
    size_t vc = 0;
    for (size_t i = 0; i < total; ) {
        size_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) valid[vc++] = diffs[i];
        i = j;
    }
    mem_free(diffs);

    seq_t *res = mem_new(seq_t, vc ? vc : 1);
    size_t rc = 0;
    for (size_t i = 1; i < vc; ++i) {
        if (valid[i] - valid[i - 1] == 6) res[rc++] = valid[i];
    }
    mem_free(valid);

    if (A038652_res) mem_free(A038652_res);
    A038652_res = res;
    A038652_cnt = rc;
    A038652_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038652_D == 0) A038652_build((seq_t)2000000);
    while ((idx_t)A038652_cnt < n) {
        A038652_build(A038652_D * 4);
    }
    return A038652_res[n - 1];
}
