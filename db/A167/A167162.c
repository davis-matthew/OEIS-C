/*
 * A167162  Inverse Permutation (conjectured) of Catapult Sequence (A167161).
 * https://oeis.org/A167162
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m such that A167161(m) = n; computed by simulating the
 *            catapult process until n lands in a finalized position
 * Range:     u8 n <= 28, u16 n <= 28, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *A167162_arr = NULL;
static uint64_t *A167162_inv = NULL;
static size_t A167162_cap = 0;
static uint64_t A167162_done = 0;

static void A167162_ensure(size_t needed)
{
    if (needed <= A167162_cap) return;
    size_t nc = needed * 2;
    uint64_t *na = (uint64_t *)malloc(nc * sizeof(uint64_t));
    uint64_t *ni = (uint64_t *)malloc(nc * sizeof(uint64_t));
    if (!na || !ni) { free(na); free(ni); return; }
    for (size_t i = 0; i < A167162_cap; ++i) { na[i] = A167162_arr[i]; ni[i] = A167162_inv[i]; }
    for (size_t i = A167162_cap; i < nc; ++i) { na[i] = (uint64_t)i; ni[i] = UINT64_MAX; }
    free(A167162_arr); free(A167162_inv);
    A167162_arr = na; A167162_inv = ni; A167162_cap = nc;
}

seq_t a(idx_t n)
{
    A167162_ensure((size_t)n + 4);
    while (A167162_inv[n] == UINT64_MAX) {
        uint64_t step = A167162_done;
        A167162_ensure((size_t)step + 4);
        uint64_t target = step + 1 + A167162_arr[step];
        A167162_ensure((size_t)target + 4);
        uint64_t x = A167162_arr[step + 1];
        for (uint64_t i = step + 1; i < target; ++i)
            A167162_arr[i] = A167162_arr[i + 1];
        A167162_arr[target] = x;
        A167162_inv[A167162_arr[step]] = step;
        A167162_done = step + 1;
    }
    return (seq_t)A167162_inv[n];
}
