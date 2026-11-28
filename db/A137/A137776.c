/*
 * A137776  Interleave A038504 with A131577.
 * https://oeis.org/A137776
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(2k) = A038504(k), a(2k+1) = A131577(k), where A038504(k) =
 *            4*A038504(k-1) - 6*A038504(k-2) + 4*A038504(k-3) for k >= 4,
 *            A038504(0) = 0, A038504(1) = 1, A038504(2) = 2, A038504(3) = 3;
 *            A131577(0) = 0, A131577(k) = 2^(k-1) for k > 0
 * Range:     u8 n <= 18, u16 n <= 34, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 46 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A038504_a(idx_t n)
{
    if (n <= 3) return (seq_t)n;
    seq_t x0 = (seq_t)1, x1 = (seq_t)2, x2 = (seq_t)3; /* a(i-3), a(i-2), a(i-1) for i = 4 */
    for (idx_t i = 4; i <= n; ++i) {
        seq_t pos = (seq_t)4 * x2 + (seq_t)4 * x0;
        seq_t nx = pos - (seq_t)6 * x1;
        x0 = x1;
        x1 = x2;
        x2 = nx;
    }
    return x2;
}

static seq_t A131577_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return pow2(n - 1);
}

seq_t a(idx_t n)
{
    idx_t k = n / 2;
    if (n % 2 == 0)
        return A038504_a(k);
    return A131577_a(k);
}
