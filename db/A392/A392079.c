/*
 * A392079  a(n) is the maximum count of equal differences among consecutive
 *          divisors of A259366(n).
 * https://oeis.org/A392079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = max multiplicity of a value among differences of
 *            consecutive divisors of A259366(n); computed by incremental
 *            search over integers with repeated gaps
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int A392079_cmp(const void *a, const void *b)
{
    const uint64_t *x = (const uint64_t *)a;
    const uint64_t *y = (const uint64_t *)b;
    return (*x < *y) ? -1 : (*x > *y) ? 1 : 0;
}

/* Max multiplicity of a gap value if some gap repeats, else 0. */
static int A392079_maxrep(uint64_t m)
{
    if (m < 4) return 0;
    uint64_t divs[8192];
    uint64_t gaps[8192];
    int dcnt = 0;
    for (uint64_t d = 1; d <= m / d; ++d) {
        if (m % d == 0) {
            divs[dcnt++] = d;
            if (d != m / d) divs[dcnt++] = m / d;
        }
    }
    if (dcnt <= 2) return 0;
    qsort(divs, dcnt, sizeof(uint64_t), A392079_cmp);
    int g = dcnt - 1;
    for (int i = 1; i < dcnt; ++i) gaps[i - 1] = divs[i] - divs[i - 1];
    qsort(gaps, g, sizeof(uint64_t), A392079_cmp);
    int best = 1;
    int i = 0;
    while (i < g) {
        int j = i + 1;
        while (j < g && gaps[j] == gaps[i]) ++j;
        if (j - i > best) best = j - i;
        i = j;
    }
    return best >= 2 ? best : 0;
}

static uint64_t *A392079_cache = NULL;
static size_t A392079_len = 0;
static size_t A392079_cap = 0;
static uint64_t A392079_next = 1;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A392079_len < (size_t)n) {
        int r = A392079_maxrep(A392079_next);
        if (r > 0) {
            if (A392079_len >= A392079_cap) {
                size_t nc = A392079_cap ? A392079_cap * 2 : 64;
                uint64_t *t = mem_resize(uint64_t, A392079_cache, nc);
                if (!t) abort();
                A392079_cache = t;
                A392079_cap = nc;
            }
            A392079_cache[A392079_len++] = (uint64_t)r;
        }
        ++A392079_next;
    }
    return (seq_t)A392079_cache[n - 1];
}
