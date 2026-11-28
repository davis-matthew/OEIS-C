/*
 * A101105  Row sums of triangle A101224, which is related to the Flavius
 *          sieve (A000960).
 * https://oeis.org/A101105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k) where T(n,1) = n^2-n+1 and T(n,k) =
 *            (n-k+1)*floor((T(n,k-1)-1)/(n-k+1)) for 1<k<=n (A101224)
 * Range:     u8 n <= 6, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n) {
    seq_t cur = (seq_t)n * (seq_t)n - (seq_t)n + 1;
    seq_t sum = cur;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t denom = (seq_t)(n - i + 1);
        cur = denom * ((cur - 1) / denom);
        sum += cur;
    }
    return sum;
}
