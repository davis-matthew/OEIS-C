/*
 * A010807  19th powers: a(n) = n^19.
 * https://oeis.org/A010807
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, mult, easy
 * Formula:   a(n) = n^19
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 3, u64 n <= 10, u128 n <= 106,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t result = 1;          /* multiplicative identity */
    seq_t base   = (seq_t)n;   /* convert index to seq_t */

    for (int i = 0; i < 19; ++i)
        result *= base;        /* multiply 19 times */

    return result;
}
