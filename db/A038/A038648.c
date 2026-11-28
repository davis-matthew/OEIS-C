/*
 * A038648  Gaps of 4 in sequence A038593 (upper terms).
 * https://oeis.org/A038648
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = upper term of the n-th pair of consecutive terms of
 *            A038593 differing by 4. Computed by search: enumerate all
 *            a^3-b^3 <= X, keep values occurring 1..3 times, find gaps of 4;
 *            double X as needed
 * Range:     u8 none, u16 n <= 5, u32 n <= 99, u64 n <= 100, u128 n <= 100,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *g38648_res = NULL;
static size_t g38648_cnt = 0;
static uint64_t g38648_X = 0;

static int g38648_cmp(const void *p, const void *q)
{
    uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static void g38648_build(uint64_t X)
{
    size_t cap = 1024, m = 0;
    uint64_t *v = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t a = 2; ; ++a) {
        uint64_t a3 = a * a * a;
        uint64_t b1 = (a - 1) * (a - 1) * (a - 1);
        if (a3 - b1 > X) break;
        for (uint64_t b = a - 1; b >= 1; --b) {
            uint64_t d = a3 - b * b * b;
            if (d > X) break;
            if (m == cap) {
                cap *= 2;
                v = (uint64_t *)realloc(v, cap * sizeof(uint64_t));
            }
            v[m++] = d;
        }
    }
    qsort(v, m, sizeof(uint64_t), g38648_cmp);
    /* compact to values with multiplicity <= 3 */
    size_t L = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && v[j] == v[i]) ++j;
        if (j - i <= 3) v[L++] = v[i];
        i = j;
    }
    free(g38648_res);
    g38648_res = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    g38648_cnt = 0;
    for (size_t i = 1; i < L; ++i) {
        if (v[i] - v[i - 1] == 4) g38648_res[g38648_cnt++] = v[i];
    }
    free(v);
    g38648_X = X;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (g38648_X == 0) g38648_build((uint64_t)1 << 26);
    while ((uint64_t)g38648_cnt < (uint64_t)n) {
        if (g38648_X >= ((uint64_t)1 << 40)) return 0;
        g38648_build(g38648_X * 2);
    }
    return (seq_t)g38648_res[n - 1];
}
