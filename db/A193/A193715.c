/*
 * A193715  Positions of triangular numbers (A000217) in the union of squares
 *          and triangular numbers (A005214).
 * https://oeis.org/A193715
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th triangular number in the sorted
 *            union of squares and triangular numbers. Computed as a(n) = #S(≤
 *            t_n) where t_n = n*(n+1)/2 and S is the set of squares ∪
 *            triangular numbers
 * Range:     u8 n <= 3, u16 n <= 63, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   ipow_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/ipow_i32.h"

/* Floor square root by binary search */
static inline seq_t floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

/* positive square-triangular numbers <= x: 1, 36, 1225, 41616, 1413721,
   48024900, ... from N(k+1) = 34 N(k) - N(k-1) + 2 (the old table had wrong
   entries from 48294400 on; 48024900 = 6930^2 = t(9800)) */
static size_t count_square_triangular_leq(seq_t x)
{
    seq_t prev = 0, cur = 1;
    size_t c = 0;
    while (cur <= x) {
        seq_t next = (seq_t)34 * cur - prev + (seq_t)2;
        c++;
        if (next <= cur) break;          /* wrapped at a fixed width */
        prev = cur;
        cur = next;
    }
    return c;
}

seq_t a(idx_t n)
{
    /* triangular number t_n = n*(n+1)/2 */
    seq_t t = (seq_t)n * ((seq_t)(n + 1)) / 2;

    /* count squares <= t */
    seq_t sq = floor_sqrt(t);

    /* count triangular numbers <= t.
       For t = k*(k+1)/2, k = floor((sqrt(1+8t)-1)/2)   */
    seq_t eight_t = t * ((seq_t)8);
    seq_t sqrt_val = floor_sqrt(eight_t + ((seq_t)1));
    seq_t tr = (sqrt_val - ((seq_t)1)) / ((seq_t)2);

    /* subtract duplicates (numbers that are both square and triangular) */
    seq_t dup = (seq_t)count_square_triangular_leq(t);

    return sq + tr - dup;
}
