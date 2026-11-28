/*
 * A064579  Inverse permutation to A054082.
 * https://oeis.org/A064579
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = m such that A054082(m) = n (inverse permutation, computed
 *            by simulating A054082)
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A064579_pos = NULL;
static uint64_t A064579_cap = 0;
static uint64_t A064579_small = 3;
static uint64_t A064579_k = 2;

static void A064579_ensure(uint64_t x)
{
    if (x < A064579_cap)
        return;
    uint64_t nc = A064579_cap ? A064579_cap * 2 : 256;
    while (nc <= x)
        nc *= 2;
    uint64_t *t = (uint64_t *)realloc(A064579_pos, (size_t)nc * sizeof(uint64_t));
    if (!t)
        abort();
    memset(t + A064579_cap, 0, (size_t)(nc - A064579_cap) * sizeof(uint64_t));
    A064579_pos = t;
    A064579_cap = nc;
}

seq_t a(idx_t n)
{
    if (A064579_pos == NULL) {
        A064579_ensure(255);
        A064579_pos[1] = 2;
        A064579_pos[2] = 1;
    }
    uint64_t target = (uint64_t)n;
    while (target >= A064579_cap || A064579_pos[target] == 0) {
        uint64_t k = A064579_k;
        uint64_t p = A064579_small;
        uint64_t q = p + k - 1;
        A064579_ensure(q + 1);
        A064579_pos[q] = 2 * k - 1;
        A064579_pos[p] = 2 * k;
        for (;;) {
            A064579_ensure(A064579_small + 1);
            if (A064579_pos[A064579_small] == 0)
                break;
            A064579_small++;
        }
        A064579_k++;
    }
    return (seq_t)A064579_pos[target];
}
