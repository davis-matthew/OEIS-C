/*
 * A038649  Gaps of 5 in sequence A038593 (lower terms).
 * https://oeis.org/A038649
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k in A038593 such that the next term of A038593 is
 *            k+5 (computed by generating all cube differences a^3-b^3 up to a
 *            complete bound, sorting, keeping those with <=3 representations,
 *            and scanning for consecutive gaps of 5)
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

static int A038649_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return p < q ? -1 : (p > q ? 1 : 0);
}

static uint64_t *A038649_res = NULL;
static size_t A038649_cnt = 0;
static uint64_t A038649_amax = 0;

static void A038649_build(uint64_t amax)
{
    uint64_t T = 3 * amax * amax - 3 * amax + 1;
    size_t cap = 1 << 20, m = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t a = 2; a <= amax; ++a) {
        uint64_t a3 = a * a * a;
        for (uint64_t b = a - 1; b >= 1; --b) {
            uint64_t v = a3 - b * b * b;
            if (v > T) break;
            if (m == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[m++] = v;
        }
    }
    qsort(d, m, sizeof(uint64_t), A038649_cmp);
    /* unique values with count <= 3 */
    uint64_t *u = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    size_t k = 0;
    for (size_t i = 0; i < m;) {
        size_t j = i + 1;
        while (j < m && d[j] == d[i]) ++j;
        if (j - i <= 3) u[k++] = d[i];
        i = j;
    }
    free(d);
    uint64_t *r = (uint64_t *)malloc((k + 1) * sizeof(uint64_t));
    size_t rc = 0;
    for (size_t i = 0; i + 1 < k; ++i)
        if (u[i + 1] - u[i] == 5) r[rc++] = u[i];
    free(u);
    if (A038649_res) free(A038649_res);
    A038649_res = r;
    A038649_cnt = rc;
    A038649_amax = amax;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038649_amax == 0) A038649_build(1500);
    while (A038649_cnt < (size_t)n) A038649_build(A038649_amax * 2);
    return (seq_t)A038649_res[n - 1];
}
