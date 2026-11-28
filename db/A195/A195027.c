/*
 * A195027  a(n) = 2*n*(7*n + 5).
 * https://oeis.org/A195027
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2*n*(7*n + 5)
 * Range:     u8 n <= 3, u16 n <= 68, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t term = nn * (((seq_t)7 * nn) + (seq_t)5);
    term *= (seq_t)2;
    return term;
}
