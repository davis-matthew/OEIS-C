/*
 * A038646  Gaps of 3 in sequence A038593 (upper terms).
 * https://oeis.org/A038646
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Find every difference x^3 - y^3 (x > y > 0) up to a
 *            bound D, written as d = k*(3*y^2 + 3*k*y + k^2) with k = x - y.
 *            Keep the values that have at most 3 representations: these are
 *            the terms of A038593 up to D. a(n) is the n-th term t of A038593
 *            where t minus the previous term equals 3. If...
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A038646_cmp_u64(const void *v1, const void *v2)
{
    uint64_t x = *(const uint64_t *)v1;
    uint64_t y = *(const uint64_t *)v2;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

static uint64_t *A038646_res = NULL;
static size_t A038646_cnt = 0;
static uint64_t A038646_D = 0;

static void A038646_build(uint64_t D)
{
    /* count pairs first */
    size_t total = 0;
    for (uint64_t k = 1; k * k * k <= D; ++k) {
        for (uint64_t y = 1; ; ++y) {
            uint64_t d = k * (3 * y * y + 3 * k * y + k * k);
            if (d > D) break;
            ++total;
        }
    }
    uint64_t *diffs = (uint64_t *)malloc((total + 1) * sizeof(uint64_t));
    size_t idx = 0;
    for (uint64_t k = 1; k * k * k <= D; ++k) {
        for (uint64_t y = 1; ; ++y) {
            uint64_t d = k * (3 * y * y + 3 * k * y + k * k);
            if (d > D) break;
            diffs[idx++] = d;
        }
    }
    qsort(diffs, total, sizeof(uint64_t), A038646_cmp_u64);

    uint64_t *res = (uint64_t *)malloc((total + 1) * sizeof(uint64_t));
    size_t rc = 0;
    bool have_prev = false;
    uint64_t prev = 0;
    for (size_t i = 0; i < total; ) {
        size_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) {
            if (have_prev && diffs[i] - prev == 3) res[rc++] = diffs[i];
            prev = diffs[i];
            have_prev = true;
        }
        i = j;
    }
    free(diffs);

    if (A038646_res) free(A038646_res);
    A038646_res = res;
    A038646_cnt = rc;
    A038646_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038646_D == 0) A038646_build((uint64_t)1 << 24);
    while ((idx_t)A038646_cnt < n) {
        A038646_build(A038646_D * 2);
    }
    return (seq_t)A038646_res[n - 1];
}
