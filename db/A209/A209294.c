/*
 * A209294  a(n) = (7*n^2 - 7*n + 4)/2.
 * https://oeis.org/A209294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (7*n^2 - 7*n + 4)/2
 * Range:     u8 n <= 6, u16 n <= 97, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t num = 7 * (nn * (nn - 1)) + 4;   /* 7*n*(n-1) + 4  */
    return num / 2;
}
