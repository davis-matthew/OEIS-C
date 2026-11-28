/*
 * A048729  Differences between A008587 (multiples of 5) and A048725.
 * https://oeis.org/A048729
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 5*n - (n XOR 4*n)
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A008587_a(idx_t n)
{
    return (seq_t)n * 5;
}

static seq_t A048725_a(idx_t n)
{
    seq_t x = (seq_t)n;
    return x ^ (x << 2);
}

seq_t a(idx_t n)
{
    return A008587_a(n) - A048725_a(n);
}
