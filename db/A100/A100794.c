/*
 * A100794  First differences of A060530.
 * https://oeis.org/A100794
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A060530(n+1) - A060530(n) * = (12n^11 + 66n^10 + 220n^9 +
 *            495n^8 + 792n^7 + 966n^6 * + 936n^5 + 750n^4 + 522n^3 + 303n^2 +
 *            122n + 24)/24 * Horner's rule is evaluated while keeping the
 *            running value as 24*Q + R * (0 <= R < 24), so no intermediate is
 *            larger than the final result
 * Range:     u8 n <= 0, u16 n <= 2, u32 n <= 7, u64 n <= 59, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    static const unsigned c[12] = {24, 122, 303, 522, 750, 936, 966, 792, 495, 220, 66, 12};
    seq_t x = (seq_t)n;
    seq_t Q = 0;
    seq_t R = 0;
    int j;
    for (j = 11; j >= 0; j--) {
        /* v = 24*Q + R  ->  v*x + c[j] = 24*(Q*x) + (R*x + c[j]) */
        seq_t t = R * x + (seq_t)c[j];
        Q = Q * x + t / 24;
        R = t % 24;
    }
    return Q;
}
