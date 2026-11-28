/*
 * A203765  Square root of A203764(n).
 * https://oeis.org/A203765
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(A203764(n)) = prod_{k=1..floor(n/2)} (k^2 - k*y +
 *            y^2) * (y if n is odd else 1), y = ceil((n+1)/2)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 12, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t y = (seq_t)((n + 2) >> 1);
    seq_t result = (seq_t)1;
    idx_t K = n >> 1;
    for (idx_t i = 1; i <= K; ++i) {
        seq_t k = (seq_t)i;
        result *= k * k - k * y + y * y;
    }
    if (n & 1) result *= y;
    return result;
}
