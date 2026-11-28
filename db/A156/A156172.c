/*
 * A156172  Twice A002437.
 * https://oeis.org/A156172
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A002437(n) = 2*A000364(n)*(3^(2*n+1)+1)/4, where
 *            A000364(n) = A000111(2n) (Euler zigzag numbers via the
 *            Seidel-Entringer triangle)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 4, u64 n <= 8, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A156172_zig = NULL;
static idx_t A156172_zcap = 0;

static void A156172_build(idx_t m) {
    idx_t cap = m + 1;
    idx_t grow = A156172_zcap + A156172_zcap / 2;
    idx_t k, j;
    seq_t *z, *prev, *cur, *tmp;
    if (cap < grow) cap = grow;
    if (cap < 16) cap = 16;
    z = mem_new(seq_t, (size_t)cap);
    prev = mem_new(seq_t, (size_t)cap);
    cur = mem_new(seq_t, (size_t)cap);
    prev[0] = 1;
    z[0] = 1;
    for (k = 1; k < cap; k++) {
        cur[0] = 0;
        for (j = 1; j <= k; j++)
            cur[j] = cur[j - 1] + prev[k - j];
        z[k] = cur[k];
        tmp = prev; prev = cur; cur = tmp;
    }
    mem_free(prev);
    mem_free(cur);
    if (A156172_zig != NULL) mem_free(A156172_zig);
    A156172_zig = z;
    A156172_zcap = cap;
}

seq_t a(idx_t n) {
    idx_t m = 2 * n;
    idx_t i;
    seq_t c = 1;
    if (m >= A156172_zcap) A156172_build(m);
    for (i = 0; i < n; i++)
        c = c * 9 - 2;
    return (seq_t)2 * A156172_zig[m] * c;
}
