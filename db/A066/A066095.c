/*
 * A066095  Duplicate of A003622.
 * https://oeis.org/A066095
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = floor((n+1)*phi) + n, phi = (1+sqrt(5))/2, i.e.
 *            A003622(n+1); floor(m*phi) = floor((m + isqrt(5*m^2))/2)
 * Range:     i8 n <= 4, i16 n <= 23, i32 n <= 23, i64 n <= 23, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A066095_isqrt(seq_t x) {
    if (x <= 0) return 0;
    if (x < 4) return 1;
    seq_t r = x;
    seq_t y = x / 2 + 1;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

seq_t a(idx_t n) {
    seq_t m = (seq_t)n + 1;
    seq_t s = A066095_isqrt(5 * m * m);
    seq_t m_phi = (m + s) / 2;
    return m_phi + m - 1;
}
