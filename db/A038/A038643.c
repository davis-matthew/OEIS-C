/*
 * A038643  Gaps of 2 in sequence A038593 (lower terms).
 * https://oeis.org/A038643
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that k and k+2 are consecutive terms of
 *            A038593 (differences of positive cubes with 1-3
 *            representations); computed by enumerating cube differences up to
 *            a doubling limit, sorting, and scanning for gaps of 2
 * Range:     u8 n <= 2, u16 n <= 30, u32 n <= 400, u64 n <= 400,
 *            u128 n <= 400, big any n
 * Validated: full, pass, 400 terms through n = 400 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int cmp_u64_a038643(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q);
}

static uint64_t *g_res_a038643 = NULL;
static size_t g_cnt_a038643 = 0;
static uint64_t g_limit_a038643 = 0;

static void build_a038643(uint64_t L)
{
    size_t cap = 1024, m = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t a = 2; ; ++a) {
        uint64_t a3 = a * a * a;
        if (a3 - (a - 1) * (a - 1) * (a - 1) > L) break;
        for (uint64_t b = a - 1; b >= 1; --b) {
            uint64_t v = a3 - b * b * b;
            if (v > L) break;
            if (m == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[m++] = v;
        }
    }
    qsort(d, m, sizeof(uint64_t), cmp_u64_a038643);

    /* keep distinct values with at most 3 representations, then find gaps of 2 */
    free(g_res_a038643);
    g_res_a038643 = (uint64_t *)malloc((m / 2 + 4) * sizeof(uint64_t));
    g_cnt_a038643 = 0;
    bool have_prev = false;
    uint64_t prev = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && d[j] == d[i]) ++j;
        if (j - i <= 3) {
            if (have_prev && d[i] == prev + 2)
                g_res_a038643[g_cnt_a038643++] = prev;
            prev = d[i];
            have_prev = true;
        }
        i = j;
    }
    free(d);
    g_limit_a038643 = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (g_limit_a038643 == 0) build_a038643(65536);
    while (g_cnt_a038643 < n) build_a038643(g_limit_a038643 * 2);
    return (seq_t)g_res_a038643[n - 1];
}
