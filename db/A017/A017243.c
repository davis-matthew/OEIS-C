/*
 * A017243  a(n) = (9*n + 6)^11.
 * https://oeis.org/A017243
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (9*n + 6)^11
 * Range:     u8 none, u16 none, u32 n <= 0, u64 n <= 5, u128 n <= 353,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t base = ((seq_t)n * 9) + 6;   /* base = 9*n + 6 */
    seq_t result = 1;
    for (idx_t i = 0; i < 11; ++i)
        result *= base;                /* result *= base 11 times */
    return result;
}
