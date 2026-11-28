/*
 * A038644  Gaps of 2 in sequence A038593 (upper terms).
 * https://oeis.org/A038644
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term m of A038593 such that m-2 is also in A038593
 *            (consecutive terms differing by 2); computed by search:
 *            enumerate differences of positive cubes up to a bound, keep
 *            those occurring <=3 times, find gaps of 2, enlarge bound until n
 *            terms found
 * Range:     u8 n <= 1, u16 none, u32 n <= 400, u64 n <= 400, u128 n <= 400,
 *            big any n
 * Validated: full, pass, 400 terms through n = 400 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038644_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*y < *x) return 1;
    return 0;
}

static seq_t *A038644_res = NULL;
static size_t A038644_cnt = 0;
static seq_t A038644_L = 0;

static void A038644_build(seq_t L)
{
    /* count pairs */
    size_t total = 0;
    for (int pass = 0; pass < 2; ++pass) {
        /* pass 0 counts, pass 1 fills (diffs allocated between) */
    }
    seq_t *diffs = NULL;
    size_t idx = 0;
    for (int pass = 0; pass < 2; ++pass) {
        idx = 0;
        for (idx_t a = 2;; ++a) {
            seq_t a3 = (seq_t)a * (seq_t)a * (seq_t)a;
            seq_t pm = (seq_t)(a - 1);
            if (a3 - pm * pm * pm > L) break;
            for (idx_t b = a - 1; b >= 1; --b) {
                seq_t d = a3 - (seq_t)b * (seq_t)b * (seq_t)b;
                if (d > L) break;
                if (pass == 1) diffs[idx] = d;
                ++idx;
            }
        }
        if (pass == 0) {
            total = idx;
            diffs = mem_new(seq_t, total + 1);
        }
    }
    mem_qsort(diffs, total, sizeof(seq_t), A038644_cmp);

    seq_t *valid = mem_new(seq_t, total + 1);
    size_t vn = 0;
    for (size_t i = 0; i < total;) {
        size_t j = i + 1;
        while (j < total && !(diffs[i] < diffs[j])) ++j;
        if (j - i <= 3) valid[vn++] = diffs[i];
        i = j;
    }
    mem_free(diffs);

    size_t c = 0;
    for (size_t i = 1; i < vn; ++i)
        if (valid[i] - valid[i - 1] == 2) ++c;
    seq_t *res = mem_new(seq_t, c + 1);
    c = 0;
    for (size_t i = 1; i < vn; ++i)
        if (valid[i] - valid[i - 1] == 2) res[c++] = valid[i];
    mem_free(valid);

    if (A038644_res) mem_free(A038644_res);
    A038644_res = res;
    A038644_cnt = c;
    A038644_L = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038644_res == NULL) A038644_build((seq_t)1000000);
    while ((idx_t)A038644_cnt < n) {
        A038644_build(A038644_L * 4);
    }
    return A038644_res[n - 1];
}
