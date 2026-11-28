/*
 * A038636  Numbers k such that k-th and (k+1)-st term of A038593 differ by 5.
 * https://oeis.org/A038636
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index with A038593(k+1) - A038593(k) = 5; computed
 *            by enumerating all cube differences up to a growing bound D
 *            (complete counts), keeping those with <=3 representations, then
 *            scanning for gaps of 5
 * Range:     u8 n <= 2, u16 n <= 24, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038636_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return p < q ? -1 : (p > q ? 1 : 0);
}

static uint64_t *A038636_ks = NULL;
static size_t A038636_cnt = 0;
static uint64_t A038636_D = 0;

static void A038636_build(uint64_t D)
{
    size_t cap = 1024, m = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t b = 1; 3 * b * b + 3 * b + 1 <= D; ++b) {
        uint64_t b3 = b * b * b;
        for (uint64_t a = b + 1; ; ++a) {
            uint64_t v = a * a * a - b3;
            if (v > D) break;
            if (m == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[m++] = v;
        }
    }
    qsort(d, m, sizeof(uint64_t), A038636_cmp);
    /* compress to valid terms (count <= 3), in place */
    size_t w = 0;
    for (size_t i = 0; i < m; ) {
        size_t j = i + 1;
        while (j < m && d[j] == d[i]) ++j;
        if (j - i <= 3) d[w++] = d[i];
        i = j;
    }
    uint64_t *ks = (uint64_t *)malloc((w + 1) * sizeof(uint64_t));
    size_t c = 0;
    for (size_t i = 0; i + 1 < w; ++i) {
        if (d[i + 1] - d[i] == 5) ks[c++] = (uint64_t)(i + 1);
    }
    free(d);
    if (A038636_ks) free(A038636_ks);
    A038636_ks = ks;
    A038636_cnt = c;
    A038636_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038636_D == 0) A038636_build(2000000ULL);
    while ((uint64_t)n > A038636_cnt) {
        A038636_build(A038636_D * 4);
    }
    return (seq_t)A038636_ks[n - 1];
}
