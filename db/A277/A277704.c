/*
 * A277704  Positions of squares in A277699.
 * https://oeis.org/A277704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th m >= 1 such that A277699(m) = A048720(m,
 *            A065621(m)) is a perfect square
 * Range:     u8 n <= 38, u16 n <= 155, u32 n <= 311, u64 n <= 311,
 *            u128 n <= 311, big any n
 * Validated: full, pass, 311 terms through n = 311 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* A277699(m), computed natively: carryless product of m and A065621(m) */
static uint64_t A277699_u64(uint64_t n)
{
    uint64_t low = n & (~n + 1);
    uint64_t r = n ^ ((n - low) << 1);
    uint64_t result = 0;
    uint64_t j = n;
    while (j) {
        if (j & 1)
            result ^= r;
        r <<= 1;
        j >>= 1;
    }
    return result;
}

static uint64_t A277704_isqrt(uint64_t x)
{
    uint64_t res = 0;
    uint64_t bit = (uint64_t)1 << 62;
    while (bit > x)
        bit >>= 2;
    while (bit) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

static bool A277704_is_sq(uint64_t v)
{
    unsigned t = (unsigned)(v & 15);
    if (t != 0 && t != 1 && t != 4 && t != 9)
        return false;
    uint64_t s = A277704_isqrt(v);
    return s * s == v;
}

static uint64_t *A277704_pos = NULL;
static size_t A277704_cnt = 0;
static size_t A277704_cap = 0;
static uint64_t A277704_last = 0;

seq_t a(idx_t n)
{
    while ((idx_t)A277704_cnt < n) {
        A277704_last++;
        if (A277704_is_sq(A277699_u64(A277704_last))) {
            if (A277704_cnt == A277704_cap) {
                size_t nc = A277704_cap ? 2 * A277704_cap : 256;
                uint64_t *p = (uint64_t *)realloc(A277704_pos, nc * sizeof(uint64_t));
                if (!p)
                    return 0;
                A277704_pos = p;
                A277704_cap = nc;
            }
            A277704_pos[A277704_cnt++] = A277704_last;
        }
    }
    return (seq_t)A277704_pos[n - 1];
}
