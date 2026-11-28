/*
 * A134508  Row sums of triangle A134507.
 * https://oeis.org/A134508
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A000071(n+2) + A029907(n) - n = Fibonacci(n+2) - 1 +
 *            A029907(n) - n, where A029907(k+1) = A029907(k) + A029907(k-1) +
 *            Fibonacci(k), A029907(0) = 0, A029907(1) = 1
 * Range:     u8 n <= 9, u16 n <= 19, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t b0 = 0, b1 = 1;   /* A029907(i-1), A029907(i) */
    seq_t fp = 1, fq = 1;   /* F(i), F(i+1) */
    idx_t i;
    for (i = 1; i < n; i++) {
        seq_t nb = b1 + b0 + fp;
        b0 = b1;
        b1 = nb;
        seq_t t = fp + fq;
        fp = fq;
        fq = t;
    }
    /* fp = F(n), fq = F(n+1), b1 = A029907(n) */
    return fp + fq - 1 + b1 - (seq_t)n;
}
