/*
 * A265366  Permutation of nonnegative integers: a(n) = A263273(A264978(n)).
 * https://oeis.org/A265366
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A263273(A264978(n)), where A264978(n) = A263273(8*n)/8
 *            and A263273 is the bijective base-3 reversal (strip factors of
 *            3, reverse base-3 digits, restore the factors of 3)
 * Range:     u8 n <= 30, u16 n <= 6561, u32 n <= 6561, u64 n <= 6561,
 *            u128 n <= 6561, big any n
 * Validated: full, pass, 6562 terms through n = 6561 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A263273_rev(seq_t x)
{
    if (x == 0)
        return 0;
    seq_t p3 = 1;
    while (x % 3 == 0) {
        x /= 3;
        p3 *= 3;
    }
    seq_t rev = 0;
    while (x > 0) {
        rev = rev * 3 + x % 3;
        x /= 3;
    }
    return rev * p3;
}

seq_t a(idx_t n)
{
    seq_t inner = A263273_rev((seq_t)n * 8) / 8;
    return A263273_rev(inner);
}
