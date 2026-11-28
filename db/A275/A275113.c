/*
 * A275113  a(n) is the minimal number of squares needed to enclose n squares
 *          with a wall so that there is a gap of at least one cell between
 *          the wall and the enclosed cells.
 * https://oeis.org/A275113
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = ceiling(2 + sqrt(8*n-4)) + 8
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A275113_isqrt(seq_t x)
{
    if (x == 0)
        return 0;
    seq_t low = 0;
    seq_t high = x;
    /* Largest r with r*r <= x, searching r in [0, min(x, 2^32-ish)] */
    if (high > 4294967296ULL) {
        high = 4294967296ULL;
        /* for wider types, expand the bound if needed */
        while (high * high <= x)
            high = high * 2;
    }
    while (low < high) {
        seq_t mid = low + (high - low + 1) / 2;
        if (mid <= x / mid)
            low = mid;
        else
            high = mid - 1;
    }
    return low;
}

seq_t a(idx_t n)
{
    seq_t val = (seq_t)n * 8 - 4;
    seq_t t = A275113_isqrt(val);
    seq_t result = 2 + t + ((t * t < val) ? 1 : 0);
    return result + 8;
}
