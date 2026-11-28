/*
 * A308155  Number of (undirected) cycles in the n-Hanoi graph.
 * https://oeis.org/A308155
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} 3^(n-k)*A125295(k-1)^3, with A125295(0)=1,
 *            A125295(m+1)=A125295(m)^2*(A125295(m)+1)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 8 terms through n = 8 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t s = 0;
    seq_t t = 1; /* A125295(k-1) */
    for (idx_t k = 1; k <= n; ++k) {
        s = s * 3 + t * t * t;
        if (k < n) {
            t = t * t * (t + 1);
        }
    }
    return s;
}
