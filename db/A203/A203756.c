/*
 * A203756  v(n+1)/v(n), where v=A203755.
 * https://oeis.org/A203756
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i=1..n} (floor(i/2)^4 + floor((n+1)/2)^4), i.e.
 *            v(n+1)/v(n) with v = A203755
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t fj = (seq_t)((n + 1) / 2);
    seq_t fj2 = fj * fj;
    seq_t fj4 = fj2 * fj2;
    seq_t result = 1;

    for (idx_t i = 1; i <= n; ++i) {
        seq_t fi = (seq_t)(i / 2);
        seq_t fi2 = fi * fi;
        result *= (fi2 * fi2 + fj4);
    }
    return result;
}
