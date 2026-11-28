/*
 * A073166  Duplicate of A050169.
 * https://oeis.org/A073166
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = gcd(C(r,k), C(r,k-1)) where r is the row with r(r-1)/2 <
 *            n <= r(r+1)/2 and k = n - r(r-1)/2 (same as A050169)
 * Range:     i8 n <= 32, i16 n <= 32, i32 n <= 32, i64 n <= 32, i128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

static inline seq_t A050169_triangular(idx_t r)
{
    return ((seq_t)r * (seq_t)(r + 1)) / 2;
}

static seq_t A050169_a(idx_t n)
{
    idx_t low  = 1;
    idx_t high = 1;

    while (A050169_triangular(high) < (seq_t)n)
    {
        if (high > UINT64_MAX / 2) { high = UINT64_MAX; break; }
        high <<= 1;
    }

    while (low < high)
    {
        idx_t mid = low + ((high - low) >> 1);
        if (A050169_triangular(mid) < (seq_t)n)
            low = mid + 1;
        else
            high = mid;
    }
    idx_t r = low;

    seq_t prev_tri = A050169_triangular(r - 1);
    idx_t k = (idx_t)((seq_t)n - prev_tri);

    seq_t c1 = binomial(r, k);
    seq_t c2 = binomial(r, k - 1);

    return gcd(c1, c2);
}

seq_t a(idx_t n)
{
    return A050169_a(n);
}
