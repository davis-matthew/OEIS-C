/*
 * A159925  Row sums of triangle A159924.
 * https://oeis.org/A159925
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = R(n), R(1) = 1, R(m) = R(m-1) + (m-1)*S(m-1) + 1, S(m) =
 *            S(m-1) + R(m), S(1) = 1 (S = sum of rows 1..m of A159924)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 19, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 449 terms through n = 449 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    seq_t R = 1, S = 1;
    for (idx_t i = 2; i <= n; ++i) {
        R = R + (seq_t)(i - 1) * S + 1;
        S = S + R;
    }
    return R;
}
