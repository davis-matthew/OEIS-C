/*
 * A027828  First differences of A010785.
 * https://oeis.org/A027828
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A010785(n+1) - A010785(n), where A010785(0)=0 and
 *            A010785(m) is the digit ((m-1)%9)+1 repeated ((m-1)/9)+1 times
 * Range:     u8 n <= 27, u16 n <= 45, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A010785_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    idx_t k    = n - 1;
    idx_t len  = k / 9 + 1;
    seq_t digit = (seq_t)(k % 9) + 1;

    seq_t result = (seq_t)0;
    for (idx_t i = 0; i < len; ++i)
    {
        result = result * 10 + digit;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A010785_a(n + 1) - A010785_a(n);
}
