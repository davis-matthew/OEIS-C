/*
 * A339812  Number of prime divisors of (A019565(n) - 1), counted with
 *          multiplicity.
 * https://oeis.org/A339812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = bigomega(A019565(n) - 1), A019565(n) = product of prime(i+1) over set bits i of n
 *            (128-bit factorisation)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/factor_u128.h"

seq_t a(idx_t n)
{
    static const uint32_t P[24] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89};
    uint64_t m = (uint64_t)n;
    fu128 prod = 1;
    for (int b = 0; m; b++, m >>= 1) if (m & 1) prod *= P[b];   /* n < 2^24: prod < 2^115 */
    prod -= 1;
    if (prod <= 1) return 0;
    fu128 pr[64];
    int ex[64], c = factor_u128(prod, pr, ex), t = 0;
    for (int i = 0; i < c; i++) t += ex[i];
    return (seq_t)t;
}
