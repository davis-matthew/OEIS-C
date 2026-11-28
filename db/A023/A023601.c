/*
 * A023601  Convolution of A023532 and odd numbers.
 * https://oeis.org/A023601
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A023532(k)*(2*(n-k)+1) = n^2 - Sum_{m>=1,
 *            m(m+3)/2<=n} (2*(n - m(m+3)/2) + 1)
 * Range:     u8 n <= 18, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t res = N * N;
    for (uint64_t m = 1; ; m++) {
        seq_t k = (seq_t)m * ((seq_t)m + 3) / 2;
        if (k > N) break;
        res -= 2 * (N - k) + 1;
    }
    return res;
}
