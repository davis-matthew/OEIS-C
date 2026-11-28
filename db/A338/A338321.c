/*
 * A338321  Trace of complement matrix for polynomial triangle centers of
 *          degree n (on the Nagel line).
 * https://oeis.org/A338321
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2*A001399(n) - A001399(n-1), where A001399(m) =
 *            floor(((m+3)^2 + 6)/12)
 * Range:     u8 n <= 12, u16 n <= 252, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A001399_a(idx_t n)
{
    seq_t n_plus_3 = (seq_t)n + 3;
    seq_t numerator = n_plus_3 * n_plus_3 + 6;
    return numerator / 12;
}

seq_t a(idx_t n)
{
    return (seq_t)2 * A001399_a(n) - A001399_a(n - 1);
}
