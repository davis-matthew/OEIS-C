/*
 * A277825  a(n) = A048725(A065621(n)) = A048720(A065621(n),5).
 * https://oeis.org/A277825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A048725(A065621(n)) = m XOR (4*m), where m = n XOR 2*(n -
 *            lowbit(n))
 * Range:     u8 n <= 32, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A065621_a(idx_t n)
{
    seq_t n_t = (seq_t)n;
    idx_t low = n & (idx_t)(0 - n);
    seq_t low_t = (seq_t)low;
    return n_t ^ ((n_t - low_t) << 1);
}

static seq_t A048725_a(seq_t x)
{
    return x ^ (x << 2);
}

seq_t a(idx_t n)
{
    return A048725_a(A065621_a(n));
}
