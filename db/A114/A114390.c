/*
 * A114390  a(n) = A065621(n^2).
 * https://oeis.org/A114390
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065621(n^2), where A065621(m) = m XOR ((m - lowbit(m))
 *            << 1)
 * Range:     u8 n <= 11, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A065621_a(seq_t m)
{
    seq_t low = m & (seq_t)(~m + 1);
    return m ^ ((m - low) << 1);
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    m = m * m;
    return A065621_a(m);
}
