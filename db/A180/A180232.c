/*
 * A180232  a(n) = n*(17*n - 13)/2.
 * https://oeis.org/A180232
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n*(17*n - 13)/2
 * Range:     u8 n <= 4, u16 n <= 62, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t nn  = (seq_t)n;
    seq_t temp = (seq_t)17 * nn - (seq_t)13;
    seq_t prod = nn * temp;
    return prod / 2;
}
