/*
 * A192343  Coefficient of x in the reduction of n-th polynomial at A158983 by
 *          x^2->x+2.
 * https://oeis.org/A192343
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = c1_{n-1}, where c0_0 = 2, c1_0 = 1, c0_{k+1} = c0_k^2 +
 *            2*c1_k^2 + 1, c1_{k+1} = 2*c0_k*c1_k + c1_k^2 (squaring c0 +
 *            c1*x modulo x^2 = x + 2, then adding 1)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    idx_t k = n - 1;
    seq_t c0 = 2;
    seq_t c1 = 1;

    for (idx_t i = 0; i < k; ++i) {
        seq_t c1sq = c1 * c1;
        seq_t c0c1 = c0 * c1;

        seq_t new_c0 = c0 * c0 + c1sq + c1sq + 1;
        seq_t new_c1 = c0c1 + c0c1 + c1sq;

        c0 = new_c0;
        c1 = new_c1;
    }
    return c1;
}
