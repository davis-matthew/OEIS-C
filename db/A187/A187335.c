/*
 * A187335  Complement of A187334.
 * https://oeis.org/A187335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 15*floor((n-1)/10) + C[(n-1) mod 10], C =
 *            {2,3,5,6,8,9,11,12,13,14}; the complement of A187334 (values =
 *            0,1,4,7,10 mod 15) in the positive integers
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    static const int C[10] = {2, 3, 5, 6, 8, 9, 11, 12, 13, 14};
    idx_t m = n - 1;
    seq_t q = (seq_t)(m / 10);
    int r = (int)(m % 10);
    return (15 * q) + (seq_t)C[r];
}
