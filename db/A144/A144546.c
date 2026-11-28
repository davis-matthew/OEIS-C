/*
 * A144546  A bisection of A028666.
 * https://oeis.org/A144546
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A028666(2*n+1), where A028666(m) = 4^m *
 *            Product_{k=0..m-1} (4^m - 4^k)
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 1, u64 n <= 2, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A144546_a(idx_t m)
{
    seq_t pow4n = 1;
    for (idx_t i = 0; i < m; ++i)
        pow4n *= 4;

    seq_t result = 1;
    seq_t pow4k = 1;
    for (idx_t k = 0; k < m; ++k) {
        result *= (pow4n - pow4k);
        pow4k *= 4;
    }
    result *= pow4n;
    return result;
}

seq_t a(idx_t n)
{
    return A144546_a(2 * n + 1);
}
