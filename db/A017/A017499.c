/*
 * A017499  a(n) = (11*n + 9)^3.
 * https://oeis.org/A017499
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (11*n + 9)^3
 * Range:     u8 none, u16 n <= 2, u32 n <= 146, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n * (seq_t)11 + (seq_t)9;
    return m * m * m;
}
