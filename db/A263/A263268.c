/*
 * A263268  Inverse permutation to A263267.
 * https://oeis.org/A263268
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-indexed) of n in A263267, the breadth-first
 *            traversal of the tree with parent(m) = A049820(m) = m - d(m);
 *            computed by a divisor-count sieve plus BFS
 * Range:     u8 n <= 210, u16 n <= 8250, u32 n <= 8250, u64 n <= 8250,
 *            u128 n <= 8250, big any n
 * Validated: full, pass, 8251 terms through n = 8250 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint32_t *A263268_pos = 0;   /* value -> position+1, 0 = unknown */
static size_t A263268_cap = 0;

static void A263268_build(size_t L)
{
    uint32_t *d = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *start = (uint32_t *)calloc(L + 3, sizeof(uint32_t));
    uint32_t *kids = (uint32_t *)malloc((L + 2) * sizeof(uint32_t));
    uint32_t *fill = (uint32_t *)calloc(L + 3, sizeof(uint32_t));
    uint32_t *q = (uint32_t *)malloc((L + 2) * sizeof(uint32_t));
    uint32_t *pos = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    size_t i, j, m, head = 0, tail = 1, B = 2;

    for (i = 1; i <= L; i++)
        for (j = i; j <= L; j += i) d[j]++;
    for (m = 1; m <= L; m++) start[m - d[m] + 1]++;
    for (i = 0; i <= L + 1; i++) start[i + 1] += start[i];
    for (m = 1; m <= L; m++) {
        size_t p = m - d[m];
        kids[start[p] + fill[p]++] = (uint32_t)m;
    }
    while ((B / 2) * (B / 2) < L + 1) B += 2;
    B = B + 6;

    q[0] = 0;
    while (head < tail) {
        uint32_t k = q[head];
        if ((size_t)k + B > L) break;
        pos[k] = (uint32_t)(head + 1);
        head++;
        for (j = start[k]; j < start[k] + fill[k]; j++) q[tail++] = kids[j];
    }
    /* nodes enqueued but not yet dequeued have final positions too */
    for (i = head; i < tail; i++) pos[q[i]] = (uint32_t)(i + 1);

    free(d); free(start); free(kids); free(fill); free(q);
    free(A263268_pos);
    A263268_pos = pos;
    A263268_cap = L + 1;
}

seq_t a(idx_t n)
{
    size_t L = (size_t)n * 4 + 100;
    if (n < A263268_cap && A263268_pos[n] != 0)
        return (seq_t)(A263268_pos[n] - 1);
    if (L < A263268_cap * 2) L = A263268_cap * 2;
    for (;;) {
        A263268_build(L);
        if (n < A263268_cap && A263268_pos[n] != 0)
            return (seq_t)(A263268_pos[n] - 1);
        L *= 2;
    }
}
