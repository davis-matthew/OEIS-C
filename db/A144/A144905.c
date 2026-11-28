/*
 * A144905  a(0) = 1; thereafter a(n) = A105749(n)/n.
 * https://oeis.org/A144905
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(1) = 2, a(2) = 7; a(n) = (n-1)*((2*n-1)*a(n-1) +
 *            (n-2)*a(n-2)) for n >= 3 (this equals A105749(n)/n)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 11, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)2;
    seq_t p = (seq_t)2, c = (seq_t)7;
    for (idx_t i = 3; i <= n; ++i) {
        seq_t t = (seq_t)(2 * i - 1) * c + (seq_t)(i - 2) * p;
        t *= (seq_t)(i - 1);
        p = c;
        c = t;
    }
    return c;
}
