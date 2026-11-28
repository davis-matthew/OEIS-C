/*
 * A140066  a(n) = (5*n^2 - 11*n + 8)/2.
 * https://oeis.org/A140066
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (5*n^2 - 11*n + 8)/2
 * Range:     u8 n <= 11, u16 n <= 163, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    return ((seq_t)5 * nn * nn - (seq_t)11 * nn + (seq_t)8) / (seq_t)2;
}
