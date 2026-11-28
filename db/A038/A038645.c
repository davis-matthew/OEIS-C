/*
 * A038645  Gaps of 3 in sequence A038593 (lower terms).
 * https://oeis.org/A038645
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k in A038593 (differences of positive cubes with
 *            1..3 representations) such that the next term of A038593 is k+3.
 *            Computed by enumerating cube differences up to a growing bound,
 *            sorting and counting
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

static int cmp_u64_038645(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q) ? 1 : 0;
}

static uint64_t *res_038645 = NULL;
static size_t res_cnt_038645 = 0;

static void build_038645(uint64_t D)
{
    size_t cap = 1024, cnt = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t b = 1; 3 * b * b + 3 * b + 1 <= D; ++b) {
        uint64_t b3 = b * b * b;
        for (uint64_t a = b + 1; ; ++a) {
            uint64_t v = a * a * a - b3;
            if (v > D) break;
            if (cnt == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[cnt++] = v;
        }
    }
    qsort(d, cnt, sizeof(uint64_t), cmp_u64_038645);
    /* collect valid terms (count <= 3) in place */
    size_t m = 0;
    for (size_t i = 0; i < cnt; ) {
        size_t j = i + 1;
        while (j < cnt && d[j] == d[i]) ++j;
        if (j - i <= 3) d[m++] = d[i];
        i = j;
    }
    uint64_t *out = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    size_t oc = 0;
    for (size_t i = 0; i + 1 < m; ++i)
        if (d[i + 1] - d[i] == 3) out[oc++] = d[i];
    free(d);
    if (res_038645) free(res_038645);
    res_038645 = out;
    res_cnt_038645 = oc;
}

seq_t a(idx_t n)
{
    static uint64_t D = 0;
    if (n < 1) return 0;
    if (D == 0) { D = 4000000ULL; build_038645(D); }
    while (res_cnt_038645 < (size_t)n) {
        D *= 4;
        build_038645(D);
    }
    return (seq_t)res_038645[n - 1];
}
