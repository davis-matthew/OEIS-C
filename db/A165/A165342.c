/*
 * A165342  a(n) = A061037(n+2)/A000265(n+4).
 * https://oeis.org/A165342
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A061037(n+2)/A000265(n+4), where A061037(m) =
 *            (m^2-4)/gcd(m^2-4,4*m^2) and A000265(k) is the odd part of k
 * Range:     u8 n <= 5, u16 n <= 125, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A165342_gcd(seq_t x, seq_t y)
{
    while (y != 0)
    {
        seq_t r = x % y;
        x = y;
        y = r;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n + 2;
    seq_t sq = m * m;
    seq_t num = sq - 4;
    seq_t den = sq * 4;
    seq_t g = A165342_gcd(num, den);
    seq_t numer = num / g;

    seq_t k = (seq_t)n + 4;
    while ((k & 1) == 0)
        k >>= 1;

    return numer / k;
}
