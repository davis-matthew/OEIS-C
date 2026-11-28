/*
 * A114389  Bisection of A065621.
 * https://oeis.org/A114389
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065621(2n-1), where A065621(m) = m XOR ((m - lowbit(m))
 *            << 1)
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A065621_a(idx_t n)
{
    seq_t n_t = (seq_t)n;
    idx_t low = n & (idx_t)(0 - n);
    seq_t low_t = (seq_t)low;
    return n_t ^ ((n_t - low_t) << 1);
}

seq_t a(idx_t n)
{
    return A065621_a(2 * n - 1);
}
