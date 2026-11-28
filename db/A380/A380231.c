/*
 * A380231  Alternating row sums of triangle A237591.
 * https://oeis.org/A380231
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n - 2*A322141(n), where A322141(n) = Sum_{k even, k>=2,
 *            k(k+1)/2<=n} (P(k) - P(k+1)), P(k) = floor((n - k(k-1)/2)/k) if
 *            k(k+1)/2 <= n else 0
 * Range:     u8 n <= 649, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A380231_P(uint64_t n, uint64_t k)
{
    if (k * (k + 1) / 2 > n) return 0;
    return (n - k * (k - 1) / 2) / k;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t sum = 0;
    for (uint64_t k = 2; k * (k + 1) / 2 <= N; k += 2) {
        sum += (seq_t)(A380231_P(N, k) - A380231_P(N, k + 1));
    }
    return (seq_t)n - (seq_t)2 * sum;
}
