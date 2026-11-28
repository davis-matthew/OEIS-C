/*
 * A189629  Positions of 0 in A189628; complement of A189630.
 * https://oeis.org/A189629
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(2k-1) = 3k-2, a(2k) = 3k-1+A189628(k) (A189628(k) in {0,1});
 *            each block 3k-2..3k of A189628 holds exactly two zeros
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A189628_a(idx_t n)
{
    if ((n % 3) == 1)
        return (seq_t)0;
    if ((n % 3) == 2)
        return A189628_a((n + 1) / 3);
    return (seq_t)1 - A189628_a(n / 3);
}

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    seq_t base = (seq_t)k * 3;
    if (n & 1)
        return base - 2;
    return base - 1 + A189628_a(k);
}
