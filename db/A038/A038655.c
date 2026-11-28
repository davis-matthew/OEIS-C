/*
 * A038655  Gaps of 8 in sequence A038593 (lower terms).
 * https://oeis.org/A038655
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term t of A038593 (differences of positive cubes
 *            with 1..3 representations) whose successor in A038593 is t+8.
 *            Computed by sieve: generate all cube differences below a limit
 *            D, keep those occurring <= 3 times, scan for gaps of 8
 * Range:     u8 none, u16 n <= 20, u32 n <= 500, u64 n <= 500, u128 n <= 500,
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

static int A038655_cmp(const void *v1, const void *v2)
{
    const seq_t *x = (const seq_t *)v1;
    const seq_t *y = (const seq_t *)v2;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

static seq_t *A038655_res = NULL;
static size_t A038655_cnt = 0;
static seq_t A038655_D = 0;

/* count (fill==false) or store (fill==true) all differences < D */
static size_t A038655_gen(seq_t D, seq_t *arr)
{
    size_t m = 0;
    for (seq_t k = 1; ; ++k) {
        seq_t first = k * (3 + 3 * k + k * k);
        if (first >= D) break;
        for (seq_t b = 1; ; ++b) {
            seq_t d = k * (3 * b * b + 3 * b * k + k * k);
            if (d >= D) break;
            if (arr) arr[m] = d;
            ++m;
        }
    }
    return m;
}

static bool A038655_build(seq_t D)
{
    size_t m = A038655_gen(D, NULL);
    seq_t *arr = mem_new(seq_t, m + 1);
    A038655_gen(D, arr);
    mem_qsort(arr, m, sizeof(seq_t), A038655_cmp);
    /* keep values with multiplicity <= 3, in place */
    size_t v = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && arr[j] == arr[i]) ++j;
        if (j - i <= 3) arr[v++] = arr[i];
        i = j;
    }
    seq_t *out = mem_new(seq_t, v + 1);
    size_t c = 0;
    for (size_t i = 0; i + 1 < v; ++i) {
        if (arr[i + 1] - arr[i] == 8) out[c++] = arr[i];
    }
    mem_free(arr);
    if (A038655_res) mem_free(A038655_res);
    A038655_res = out;
    A038655_cnt = c;
    A038655_D = D;
    return true;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038655_D == 0) A038655_build((seq_t)100000);
    while ((idx_t)A038655_cnt < n) {
        seq_t nd = A038655_D * 2;
        if (nd < A038655_D) return 0;
        A038655_build(nd);
    }
    return A038655_res[n - 1];
}
