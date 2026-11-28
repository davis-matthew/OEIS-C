/*
 * A264668  a(n) = A264600(n) - A061486(n).
 * https://oeis.org/A264668
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = A264600(n) - A061486(n); A264600(10n+m) = A264600(n) +
 *            m*(n+1), A264600(0)=0; A061486(n) = Product_{digits d of n}
 *            (d+1) - 1
 * Range:     u8 n <= 407, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A264668_A264600(idx_t n)
{
    if (n < 10)
        return (seq_t)n;
    idx_t q = n / 10;
    idx_t r = n % 10;
    return A264668_A264600(q) + (seq_t)r * ((seq_t)q + 1);
}

static seq_t A264668_A061486(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t prod = 1;
    idx_t t = n;
    while (t > 0)
    {
        prod *= (seq_t)((unsigned)(t % 10) + 1);
        t /= 10;
    }
    return prod - 1;
}

seq_t a(idx_t n)
{
    return A264668_A264600(n) - A264668_A061486(n);
}
