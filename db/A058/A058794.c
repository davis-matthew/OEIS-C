/*
 * A058794  Row 3 of A007754.
 * https://oeis.org/A058794
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n^3 + 6*n^2 + 9*n + 2
 * Range:     u8 n <= 4, u16 n <= 38, u32 n <= 1623, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    return nn*nn*nn + (seq_t)6*nn*nn + (seq_t)9*nn + (seq_t)2;
}
