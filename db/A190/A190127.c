/*
 * A190127  Inverse permutation to A190126.
 * https://oeis.org/A190127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, fini, full
 * Formula:   a(n) = position of n in A190126 (numbers 1..10000 sorted by
 *            binary lexicographic order); computed by sorting and inverting
 *            the permutation
 * Range:     u8 n <= 2, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   ilog2_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/ilog2_idx.h"

static int A190127_cmp_bin(const void *pa, const void *pb) {
    idx_t x = *(const idx_t*)pa;
    idx_t y = *(const idx_t*)pb;
    if (x == y) return 0;

    idx_t lx = ilog2_idx(x) + 1;
    idx_t ly = ilog2_idx(y) + 1;

    if (lx == ly) return (x < y) ? -1 : 1;

    idx_t minlen = (lx < ly) ? lx : ly;
    idx_t mx = x >> (lx - minlen);
    idx_t my = y >> (ly - minlen);

    if (mx != my) return (mx < my) ? -1 : 1;
    return (lx < ly) ? -1 : 1;
}

static idx_t A190127_sorted[10000];
static idx_t A190127_inv[10001];
static bool A190127_init = false;

seq_t a(idx_t n) {
    if (n == 0 || n > 10000) return (seq_t)0;

    if (!A190127_init) {
        for (idx_t i = 0; i < 10000; ++i) A190127_sorted[i] = i + 1;
        qsort(A190127_sorted, 10000, sizeof(idx_t), A190127_cmp_bin);
        for (idx_t i = 0; i < 10000; ++i) A190127_inv[A190127_sorted[i]] = i + 1;
        A190127_init = true;
    }
    return (seq_t)A190127_inv[n];
}
