/*
 * A242139  Decimal equivalents of A242138.
 * https://oeis.org/A242139
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number whose binary expansion, with some leading
 *            zeros, is a block B (not all 1s) repeated m>=2 times; found by
 *            generating all B*(2^(dm)-1)/(2^d-1) up to a doubling limit, then
 *            sorting
 * Range:     u8 n <= 38, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A242139_cache = NULL;
static size_t A242139_cnt = 0;

static int A242139_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p > q) - (p < q);
}

static void A242139_build(uint64_t L)
{
    size_t cap = 1024, cnt = 0;
    uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (unsigned d = 2; d < 62; ++d) {
        uint64_t P = (uint64_t)1 << d;
        if (P + 1 > L) break;
        uint64_t R = P + 1;
        for (;;) {
            uint64_t maxB = L / R;
            if (maxB > P - 2) maxB = P - 2;
            for (uint64_t B = 1; B <= maxB; ++B) {
                if (cnt == cap) {
                    cap *= 2;
                    arr = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                }
                arr[cnt++] = B * R;
            }
            if (R > (L - 1) / P) break;
            R = R * P + 1;
            if (R > L) break;
        }
    }
    qsort(arr, cnt, sizeof(uint64_t), A242139_cmp);
    size_t u = 0;
    for (size_t i = 0; i < cnt; ++i) {
        if (u == 0 || arr[i] != arr[u - 1]) arr[u++] = arr[i];
    }
    free(A242139_cache);
    A242139_cache = arr;
    A242139_cnt = u;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    static uint64_t L = 256;
    if (A242139_cache == NULL) A242139_build(L);
    while ((uint64_t)A242139_cnt < (uint64_t)n && L < ((uint64_t)1 << 60)) {
        L *= 4;
        A242139_build(L);
    }
    if ((uint64_t)n > (uint64_t)A242139_cnt) return 0;
    return (seq_t)A242139_cache[n - 1];
}
