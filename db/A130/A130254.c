/*
 * A130254  Duplicate of A130252.
 * https://oeis.org/A130254
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = Sum_{k=1..n} ceil(log_2(3*k-1)), a(0) = 0 (duplicate of
 *            A130252)
 * Range:     i8 n <= 24, i16 n <= 57, i32 n <= 57, i64 n <= 57, i128 n <= 57,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 57 (2026-11-21)
 * Helpers:   ilog2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/ilog2.h"

static seq_t A130252_a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; ++k) {
        idx_t y = 3 * k - 1;
        unsigned f = ilog2(y);
        bool is_pow2 = ((y & (y - 1)) == 0);
        sum += (seq_t)(is_pow2 ? f : f + 1);
    }
    return sum;
}

seq_t a(idx_t n)
{
    return A130252_a(n);
}
