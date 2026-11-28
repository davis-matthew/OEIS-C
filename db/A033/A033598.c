/*
 * A033598  Duplicate of A008084.
 * https://oeis.org/A033598
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(0) = 1, a(1) = 4; for n > 1, a(n) = 2n^2 - 4n + 4 + p(n), p
 *            12-periodic {0,0,0,-1,-1,1,0,-2,0,1,-1,-1}; equivalently
 *            a(12m+k) = 288*m^2 + 48*k*m + C[k] (duplicate of A008084)
 * Range:     i8 n <= 7, i16 n <= 46, i32 n <= 46, i64 n <= 46, i128 n <= 46,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A008084_a(idx_t n)
{
    static const int C[12] = {
        2, 4, 9, 19, 35, 52, 72, 100, 131, 163, 201, 244
    };

    if (n == 0)
        return (seq_t)1;

    seq_t m = (seq_t)(n / 12);
    seq_t k = (seq_t)(n % 12);
    unsigned kint = (unsigned)(n % 12);

    return (seq_t)288 * m * m + (seq_t)48 * k * m + (seq_t)C[kint];
}

seq_t a(idx_t n)
{
    return A008084_a(n);
}
