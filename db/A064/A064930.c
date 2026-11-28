/*
 * A064930  Inverse square of A034175 considered as a permutation of the
 *          nonnegative integers (which it is conjectured to be).
 * https://oeis.org/A064930
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A034175^{-1}(A034175^{-1}(n)), where A034175(0)=0 and
 *            A034175(k) is the least unused m with A034175(k-1)+m a square;
 *            computed by generating A034175 lazily and recording the position
 *            of each value
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A064930_pos = NULL;   /* position of value v in A034175, or UNSET */
static size_t A064930_cap = 0;
static uint64_t A064930_len = 0;       /* number of terms generated */
static uint64_t A064930_last = 0;      /* last generated term */
#define A064930_UNSET UINT64_MAX

static void A064930_ensure(uint64_t v)
{
    if (v < A064930_cap) return;
    size_t nc = A064930_cap ? A064930_cap : 64;
    while ((uint64_t)nc <= v) nc <<= 1;
    uint64_t *t = (uint64_t *)realloc(A064930_pos, nc * sizeof(uint64_t));
    if (!t) exit(1);
    for (size_t i = A064930_cap; i < nc; i++) t[i] = A064930_UNSET;
    A064930_pos = t;
    A064930_cap = nc;
}

static uint64_t A064930_isqrt(uint64_t x)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

static void A064930_next(void)
{
    if (A064930_len == 0) {
        A064930_ensure(0);
        A064930_pos[0] = 0;
        A064930_last = 0;
        A064930_len = 1;
        return;
    }
    uint64_t prev = A064930_last;
    uint64_t m = A064930_isqrt(prev);
    if (m * m < prev) ++m;
    uint64_t cand;
    for (;;) {
        cand = m * m - prev;
        A064930_ensure(cand);
        if (A064930_pos[cand] == A064930_UNSET) break;
        ++m;
    }
    A064930_pos[cand] = A064930_len++;
    A064930_last = cand;
}

static uint64_t A064930_find(uint64_t v)
{
    A064930_ensure(v);
    while (A064930_pos[v] == A064930_UNSET) A064930_next();
    return A064930_pos[v];
}

seq_t a(idx_t n)
{
    uint64_t p = A064930_find((uint64_t)n);
    uint64_t q = A064930_find(p);
    return (seq_t)q;
}
