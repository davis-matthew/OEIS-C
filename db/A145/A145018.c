/*
 * A145018  a(n) = (n^2 - n + 8)/2.
 * https://oeis.org/A145018
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (n^2 - n + 8)/2
 * Range:     u8 n <= 22, u16 n <= 362, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    /* indices start at 1 */
    seq_t nn = (seq_t)n;
    return ((nn * (nn - 1)) / 2) + 4;
}
