/*
 * A038661  First gap of n in sequence A038593 (lower terms).
 * https://oeis.org/A038661
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least term of A038593 followed (in A038593) by a term
 *            exactly n larger; computed by sieve of cube differences a^3-b^3
 *            up to a growing limit D, keeping those with at most 3
 *            representations
 * Range:     u8 none, u16 n <= 13, u32 n <= 46, u64 n <= 46, u128 n <= 46,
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

static int A038661_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static seq_t *A038661_vals = NULL;
static size_t A038661_cnt = 0;
static seq_t A038661_D = 0;

static void A038661_build(seq_t D)
{
    size_t total = 0;
    seq_t a, b;
    for (a = 2; 3 * a * a - 3 * a + 1 <= D; ++a) {
        seq_t a3 = a * a * a;
        for (b = a - 1; b >= 1; --b) {
            if (a3 - b * b * b > D) break;
            total++;
        }
    }
    seq_t *diffs = mem_new(seq_t, total + 1);
    size_t idx = 0;
    for (a = 2; 3 * a * a - 3 * a + 1 <= D; ++a) {
        seq_t a3 = a * a * a;
        for (b = a - 1; b >= 1; --b) {
            seq_t d = a3 - b * b * b;
            if (d > D) break;
            diffs[idx++] = d;
        }
    }
    mem_qsort(diffs, total, sizeof(seq_t), A038661_cmp);
    seq_t *out = mem_new(seq_t, total + 1);
    size_t v = 0;
    for (size_t i = 0; i < total; ) {
        size_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) out[v++] = diffs[i];
        i = j;
    }
    mem_free(diffs);
    if (A038661_vals) mem_free(A038661_vals);
    A038661_vals = out;
    A038661_cnt = v;
    A038661_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038661_D == 0) A038661_build(1000000);
    for (;;) {
        for (size_t i = 0; i + 1 < A038661_cnt; i++) {
            if (A038661_vals[i + 1] - A038661_vals[i] == (seq_t)n)
                return A038661_vals[i];
        }
        A038661_build(A038661_D * 4);
    }
}
