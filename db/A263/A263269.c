/*
 * A263269  The right edge of irregular table A263267.
 * https://oeis.org/A263269
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A263267(A263260(n)-1): the last node of row n in the
 *            breadth-first traversal of the tree with parent(m) = A049820(m)
 *            = m - d(m), rooted at 0; computed by a divisor-count sieve plus
 *            level-by-level BFS
 * Range:     u8 n <= 38, u16 n <= 5144, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10002 terms through n = 10001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint32_t *A263269_cache = 0;
static size_t A263269_count = 0;

static int A263269_try(size_t n, size_t L)
{
    uint32_t *d = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *start = (uint32_t *)calloc(L + 3, sizeof(uint32_t));
    uint32_t *kids = (uint32_t *)malloc((L + 2) * sizeof(uint32_t));
    uint32_t *fill = (uint32_t *)calloc(L + 3, sizeof(uint32_t));
    uint32_t *q = (uint32_t *)malloc((L + 2) * sizeof(uint32_t));
    uint32_t *res = (uint32_t *)malloc((n + 1) * sizeof(uint32_t));
    size_t i, j, m, B = 0, lo, hi, tail, row;
    int ok = 1;

    if (!d || !start || !kids || !fill || !q || !res) {
        free(d); free(start); free(kids); free(fill); free(q); free(res);
        return 0;
    }
    for (i = 1; i <= L; i++)
        for (j = i; j <= L; j += i) d[j]++;
    for (m = 1; m <= L; m++) start[m - d[m] + 1]++;
    for (i = 0; i <= L + 1; i++) start[i + 1] += start[i];
    for (m = 1; m <= L; m++) {
        size_t p = m - d[m];
        kids[start[p] + fill[p]++] = (uint32_t)m;
    }
    while ((B / 2 + 1) * (B / 2 + 1) < L + 1) B += 2;
    B = B + 6;

    q[0] = 0;
    lo = 0; hi = 1; tail = 1;
    res[0] = 0;
    for (row = 1; row <= n && ok; row++) {
        size_t h;
        for (h = lo; h < hi; h++) {
            uint32_t k = q[h];
            if ((size_t)k + B > L) { ok = 0; break; }
            for (j = start[k]; j < start[k] + fill[k]; j++) q[tail++] = kids[j];
        }
        if (!ok) break;
        if (tail == hi) { ok = 0; break; }
        lo = hi; hi = tail;
        res[row] = q[hi - 1];
    }
    free(d); free(start); free(kids); free(fill); free(q);
    if (!ok) { free(res); return 0; }
    free(A263269_cache);
    A263269_cache = res;
    A263269_count = n + 1;
    return 1;
}

seq_t a(idx_t n)
{
    if ((size_t)n >= A263269_count) {
        size_t L = (size_t)n * 8 + 100;
        while (!A263269_try((size_t)n, L)) L *= 2;
    }
    return (seq_t)A263269_cache[n];
}
