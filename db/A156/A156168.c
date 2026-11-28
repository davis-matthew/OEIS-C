/*
 * A156168  A bisection of A002437.
 * https://oeis.org/A156168
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002437(2n) = A000364(2n) * (3^(4n+1)+1)/4, with
 *            A000364(k) = A000111(2k) from the Seidel-Entringer triangle;
 *            c(0)=1, c(k)=9*c(k-1)-2 for c(k)=(3^(2k+1)+1)/4
 * Range:     u8 n <= 0, u16 n <= 1, u32 n <= 2, u64 n <= 4, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A156168_zig = NULL;
static idx_t A156168_zcap = 0;

static void A156168_build(idx_t m) {
    idx_t cap = m + 1;
    idx_t grow = A156168_zcap + A156168_zcap / 2;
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
    if (A156168_zig != NULL) mem_free(A156168_zig);
    A156168_zig = z;
    A156168_zcap = cap;
}

seq_t a(idx_t n) {
    idx_t m = 4 * n;
    idx_t i;
    seq_t c = 1;
    if (m >= A156168_zcap) A156168_build(m);
    for (i = 0; i < 2 * n; i++)
        c = c * 9 - 2;
    return A156168_zig[m] * c;
}
