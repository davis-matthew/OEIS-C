/*
 * A190455  Positions of 3 in A190451.
 * https://oeis.org/A190455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th term equal to 3 in A190451, where
 *            A190451(m) = floor((4m+2)*phi) - 4*floor(m*phi) - 3 and phi =
 *            (1+sqrt(5))/2; computed by incremental search with exact integer
 *            sqrt
 * Range:     u8 n <= 63, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"

static uint64_t *A190455_pos = 0;
static size_t A190455_cnt = 0, A190455_cap = 0;
static uint64_t A190455_next = 1;

static uint64_t A190455_fl(uint64_t m)
{
    /* floor(m*phi) = (m + floor(sqrt(5 m^2))) / 2 */
    return (m + isqrt_u64(5ull * m * m)) >> 1;
}

seq_t a(idx_t n)
{
    size_t k = (size_t)n;
    while (A190455_cnt < k) {
        uint64_t m = A190455_next++;
        uint64_t v = A190455_fl(4ull * m + 2ull) - 4ull * A190455_fl(m) - 3ull;
        if (v == 3ull) {
            if (A190455_cnt == A190455_cap) {
                A190455_cap = A190455_cap ? A190455_cap * 2 : 1024;
                A190455_pos = (uint64_t *)realloc(A190455_pos, A190455_cap * sizeof(uint64_t));
            }
            A190455_pos[A190455_cnt++] = m;
        }
    }
    return (seq_t)A190455_pos[k - 1];
}
