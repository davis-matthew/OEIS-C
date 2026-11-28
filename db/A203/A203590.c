/*
 * A203590  v(n+1)/v(n), where v=A203589.
 * https://oeis.org/A203590
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i=1..n} ((2*i-1)^2 + (2*n+1)^2), i.e.
 *            v(n+1)/v(n) with v = A203589
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 4, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t result = 1;
    seq_t c = (seq_t)2 * (seq_t)n + 1;
    seq_t c2 = c * c;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t o = (seq_t)2 * (seq_t)i - 1;
        result *= (o * o + c2);
    }
    return result;
}
