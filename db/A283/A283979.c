/*
 * A283979  a(n) = (n XOR A264977(n))/4, where XOR is bitwise-xor (A003987).
 * https://oeis.org/A283979
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = (n XOR A264977(n))/4, with A264977(0)=0, A264977(1)=1,
 *            A264977(2n)=2*A264977(n), A264977(2n+1)=A264977(n) XOR
 *            A264977(n+1)
 * Range:     u8 n <= 256, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static void A264977_pair(idx_t n, seq_t *p, seq_t *q)
{
    if (n == 0) { *p = 0; *q = 1; return; }
    seq_t x, y;
    A264977_pair(n >> 1, &x, &y);
    if ((n & 1) == 0) {
        *p = x * 2;
        *q = x ^ y;
    } else {
        *p = x ^ y;
        *q = y * 2;
    }
}

seq_t a(idx_t n)
{
    seq_t x, y;
    A264977_pair(n, &x, &y);
    return (((seq_t)n) ^ x) >> 2;
}
