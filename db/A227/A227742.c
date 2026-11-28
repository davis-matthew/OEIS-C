/*
 * A227742  Fixed points of permutation A227741.
 * https://oeis.org/A227742
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A173318(2*(n-1)) + (1/2)*(1 + A005811(2*n-1)), where
 *            A173318(m) = Sum_{i=1..m} A005811(i) and A005811(i) = popcount(i
 *            XOR (i>>1))
 * Range:     u8 n <= 40, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t sum = 0;
    uint64_t m = 2 * ((uint64_t)n - 1);
    for (uint64_t i = 1; i <= m; ++i) {
        sum += (uint64_t)__builtin_popcountll(i ^ (i >> 1));
    }
    uint64_t k = 2 * (uint64_t)n - 1;
    uint64_t r = (uint64_t)__builtin_popcountll(k ^ (k >> 1));
    return (seq_t)(sum + (1 + r) / 2);
}
