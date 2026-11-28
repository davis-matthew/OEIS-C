/*
 * A100462  Leading diagonal of array in A100461.
 * https://oeis.org/A100462
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n), where T(1,k) = 2^(k-1), T(m+1,k) =
 *            (k-m)*floor((T(m,k)-1)/(k-m)) for 1 <= m < k (A100461 array)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 33, u64 n <= 65, u128 n <= 129,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t t = 1;
    for (idx_t i = 1; i < n; ++i)
        t <<= 1;
    for (idx_t i = 1; i < n; ++i) {
        seq_t d = (seq_t)(n - i);
        t = d * ((t - 1) / d);
    }
    return t;
}
