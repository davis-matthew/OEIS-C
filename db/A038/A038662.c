/*
 * A038662  First gap of n in sequence A038593 (upper terms).
 * https://oeis.org/A038662
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = upper term of the first pair of consecutive terms of
 *            A038593 differing by n. Computed by search: enumerate all cube
 *            differences up to a limit, keep those with <=3 representations,
 *            scan for the first gap n, and quadruple the limit until it is
 *            found
 * Range:     u8 n <= 3, u16 n <= 39, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038662_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q) ? 1 : 0;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t L = (uint64_t)1 << 20;
    const uint64_t LIM = (uint64_t)1 << 60;
    while (L <= LIM) {
        size_t cap = 1024, cnt = 0;
        uint64_t *v = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!v) return 0;
        for (uint64_t d = 1; ; ++d) {
            uint64_t first = d * (3 + 3 * d + d * d);
            if (first > L) break;
            for (uint64_t b = 1; ; ++b) {
                uint64_t df = d * (3 * b * b + 3 * b * d + d * d);
                if (df > L) break;
                if (cnt == cap) {
                    cap *= 2;
                    uint64_t *t = (uint64_t *)realloc(v, cap * sizeof(uint64_t));
                    if (!t) { free(v); return 0; }
                    v = t;
                }
                v[cnt++] = df;
            }
        }
        qsort(v, cnt, sizeof(uint64_t), A038662_cmp);
        /* compact to values with at most 3 representations */
        size_t m = 0;
        for (size_t i = 0; i < cnt; ) {
            size_t j = i + 1;
            while (j < cnt && v[j] == v[i]) ++j;
            if (j - i <= 3) v[m++] = v[i];
            i = j;
        }
        for (size_t i = 1; i < m; ++i) {
            if ((uint64_t)(v[i] - v[i - 1]) == (uint64_t)n) {
                uint64_t r = v[i];
                free(v);
                return (seq_t)r;
            }
        }
        free(v);
        L *= 4;
    }
    return 0;
}
