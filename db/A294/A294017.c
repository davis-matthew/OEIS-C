/*
 * A294017  Partial sums of A294016.
 * https://oeis.org/A294017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A175254(n) - A072481(n), where A175254(n) =
 *            (n+1)*Sum_{k<=n} sigma(k) - Sum_{k<=n} k*sigma(k) and A072481(n)
 *            = Sum_{k=1..n} Sum_{d=1..k} (k mod d)
 * Range:     u8 n <= 9, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t S = 0, K = 0, R = 0;
    for (idx_t d = 1; d <= n; ++d) {
        seq_t sd = (seq_t)d;
        seq_t m = (seq_t)(n / d);
        seq_t tri = m * (m + 1) / 2;
        S += sd * m;
        K += sd * sd * tri;

        /* sum_{k=d..n} (k mod d) = F(n,d) - d(d-1)/2 */
        seq_t N1 = (seq_t)n + 1;
        seq_t q = (seq_t)((idx_t)(n + 1) / d);
        seq_t r = (seq_t)((idx_t)(n + 1) % d);
        seq_t half = sd * (sd - 1) / 2;
        seq_t F = q * half + r * (r == 0 ? (seq_t)0 : (r - 1)) / 2;
        (void)N1;
        R += F - half;
    }
    return ((seq_t)n + 1) * S - K - R;
}
