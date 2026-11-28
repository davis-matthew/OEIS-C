/*
 * A190131  Inverse permutation to A190130.
 * https://oeis.org/A190131
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, fini, full
 * Formula:   a(n) = position of n in the list of 1..10000 sorted
 *            lexicographically by octal representation (inverse permutation
 *            of A190130); computed by sorting
 * Range:     u8 n <= 1, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static int A190131_cmp(const void *pa, const void *pb)
{
    uint64_t x = *(const idx_t *)pa;
    uint64_t y = *(const idx_t *)pb;
    char sx[24], sy[24];
    int lx = 0, ly = 0;
    do { sx[lx++] = (char)('0' + (x % 8)); x /= 8; } while (x);
    do { sy[ly++] = (char)('0' + (y % 8)); y /= 8; } while (y);
    int i = lx - 1, j = ly - 1;
    while (i >= 0 && j >= 0) {
        if (sx[i] != sy[j]) return sx[i] < sy[j] ? -1 : 1;
        --i; --j;
    }
    if (i < 0 && j < 0) return 0;
    return i < 0 ? -1 : 1;
}

static seq_t *A190131_cache = NULL;

seq_t a(idx_t n)
{
    const idx_t N = 10000;
    if (!A190131_cache) {
        idx_t *order = (idx_t *)malloc(N * sizeof(idx_t));
        if (!order) return 0;
        seq_t *c = mem_new(seq_t, N);
        if (!c) { free(order); return 0; }
        for (idx_t i = 0; i < N; ++i) order[i] = i + 1;
        qsort(order, (size_t)N, sizeof(idx_t), A190131_cmp);
        for (idx_t i = 0; i < N; ++i) c[order[i] - 1] = (seq_t)(i + 1);
        free(order);
        A190131_cache = c;
    }
    if (n < 1 || n > N) return 0;
    return A190131_cache[n - 1];
}
