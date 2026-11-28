/*
 * A038659  Gaps of 10 in sequence A038593 (lower terms).
 * https://oeis.org/A038659
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term k of A038593 such that the next term of A038593
 *            is k+10; computed by enumerating all cube differences <= L (L
 *            doubled until enough terms), counting representations, keeping
 *            those with 1..3 ways, then finding gaps of 10
 * Range:     u8 none, u16 n <= 27, u32 n <= 300, u64 n <= 300, u128 n <= 300,
 *            big any n
 * Validated: full, pass, 300 terms through n = 300 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038659_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q) ? 1 : 0;
}

static uint64_t *A038659_res = NULL;
static size_t A038659_cnt = 0;
static uint64_t A038659_L = 0;

static void A038659_build(uint64_t L)
{
    size_t total = 0;
    for (uint64_t b = 1; 3 * b * b + 3 * b + 1 <= L; ++b) {
        uint64_t b3 = b * b * b;
        for (uint64_t a = b + 1; a * a * a - b3 <= L; ++a) total++;
    }
    uint64_t *d = (uint64_t *)malloc((total + 1) * sizeof(uint64_t));
    size_t k = 0;
    for (uint64_t b = 1; 3 * b * b + 3 * b + 1 <= L; ++b) {
        uint64_t b3 = b * b * b;
        for (uint64_t a = b + 1; a * a * a - b3 <= L; ++a) d[k++] = a * a * a - b3;
    }
    qsort(d, total, sizeof(uint64_t), A038659_cmp);
    /* compact valid terms in place */
    size_t v = 0;
    for (size_t i = 0; i < total;) {
        size_t j = i + 1;
        while (j < total && d[j] == d[i]) ++j;
        if (j - i <= 3) d[v++] = d[i];
        i = j;
    }
    uint64_t *r = (uint64_t *)malloc((v + 1) * sizeof(uint64_t));
    size_t rc = 0;
    for (size_t i = 0; i + 1 < v; ++i)
        if (d[i + 1] - d[i] == 10) r[rc++] = d[i];
    free(d);
    if (A038659_res) free(A038659_res);
    A038659_res = r;
    A038659_cnt = rc;
    A038659_L = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038659_L == 0) A038659_build((uint64_t)1 << 16);
    while ((idx_t)A038659_cnt < n) A038659_build(A038659_L * 2);
    return (seq_t)A038659_res[n - 1];
}
