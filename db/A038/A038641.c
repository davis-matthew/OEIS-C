/*
 * A038641  Numbers k such that k-th and (k+1)-st term of A038593 differ by
 *          10.
 * https://oeis.org/A038641
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Build A038593 (differences of positive cubes with at
 *            most 3 representations) up to a bound L, then list the k with
 *            A038593(k+1) - A038593(k) = 10. Double L until there are enough
 *            terms
 * Range:     u8 n <= 6, u16 n <= 189, u32 n <= 300, u64 n <= 300,
 *            u128 n <= 300, big any n
 * Validated: full, pass, 300 terms through n = 300 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038641_cmp_u64(const void *v1, const void *v2)
{
    uint64_t x = *(const uint64_t *)v1;
    uint64_t y = *(const uint64_t *)v2;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static uint64_t *A038641_ks = NULL;   /* found k values, increasing */
static size_t A038641_kcnt = 0;
static uint64_t A038641_L = 0;

/* Rebuild all k with both A038593(k), A038593(k+1) < L */
static void A038641_build(uint64_t L)
{
    size_t cap = 1024, cnt = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t a = 2; 3 * a * a - 3 * a + 1 < L; ++a) {
        uint64_t a3 = a * a * a;
        for (uint64_t b = a - 1; b >= 1; --b) {
            uint64_t diff = a3 - b * b * b;
            if (diff >= L) break;
            if (cnt == cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[cnt++] = diff;
        }
    }
    qsort(d, cnt, sizeof(uint64_t), A038641_cmp_u64);

    /* deduplicate, keeping values with <= 3 representations */
    size_t v = 0;
    for (size_t i = 0; i < cnt; ) {
        size_t j = i + 1;
        while (j < cnt && d[j] == d[i]) ++j;
        if (j - i <= 3) d[v++] = d[i];
        i = j;
    }

    free(A038641_ks);
    size_t kcap = 64, kc = 0;
    uint64_t *ks = (uint64_t *)malloc(kcap * sizeof(uint64_t));
    for (size_t i = 1; i < v; ++i) {
        if (d[i] - d[i - 1] == 10) {
            if (kc == kcap) {
                kcap *= 2;
                ks = (uint64_t *)realloc(ks, kcap * sizeof(uint64_t));
            }
            ks[kc++] = (uint64_t)i;   /* d[i-1] = A038593(i) */
        }
    }
    free(d);
    A038641_ks = ks;
    A038641_kcnt = kc;
    A038641_L = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038641_L == 0) A038641_build((uint64_t)1 << 20);
    while (A038641_kcnt < n) A038641_build(A038641_L * 2);
    return (seq_t)A038641_ks[n - 1];
}
