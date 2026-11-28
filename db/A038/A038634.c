/*
 * A038634  Numbers k such that k-th and (k+1)-st term of A038593 differ by 3.
 * https://oeis.org/A038634
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index with A038593(k+1) - A038593(k) = 3; computed
 *            by generating all cube differences (a-b)-grouped up to a limit
 *            D, keeping those with at most 3 representations (complete for d
 *            <= D), and doubling D as needed
 * Range:     u8 n <= 2, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A038634_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q);
}

static uint64_t A038634_gen(uint64_t D, uint64_t *arr)
{
    uint64_t cnt = 0;
    for (uint64_t m = 1; ; ++m) {
        if (m * m * m + 3 * m * m + 3 * m > D) break;
        for (uint64_t b = 1; ; ++b) {
            uint64_t d = 3 * b * b * m + 3 * b * m * m + m * m * m;
            if (d > D) break;
            if (arr) arr[cnt] = d;
            ++cnt;
        }
    }
    return cnt;
}

static uint64_t *A038634_ks = NULL;
static uint64_t A038634_kc = 0;
static uint64_t A038634_D = 0;

static void A038634_build(uint64_t D)
{
    uint64_t total = A038634_gen(D, NULL);
    uint64_t *diffs = (uint64_t *)malloc((total + 1) * sizeof(uint64_t));
    A038634_gen(D, diffs);
    qsort(diffs, (size_t)total, sizeof(uint64_t), A038634_cmp);

    uint64_t *terms = (uint64_t *)malloc((total + 1) * sizeof(uint64_t));
    uint64_t tc = 0;
    for (uint64_t i = 0; i < total; ) {
        uint64_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) terms[tc++] = diffs[i];
        i = j;
    }
    free(diffs);

    uint64_t *ks = (uint64_t *)malloc((tc + 1) * sizeof(uint64_t));
    uint64_t kc = 0;
    for (uint64_t i = 0; i + 1 < tc; ++i) {
        if (terms[i + 1] - terms[i] == 3) ks[kc++] = i + 1;
    }
    free(terms);
    if (A038634_ks) free(A038634_ks);
    A038634_ks = ks;
    A038634_kc = kc;
    A038634_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038634_D == 0) A038634_build(1000000ULL);
    while (A038634_kc < (uint64_t)n) {
        A038634_build(A038634_D * 2);
    }
    return (seq_t)A038634_ks[n - 1];
}
