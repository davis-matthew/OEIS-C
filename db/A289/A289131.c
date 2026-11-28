/*
 * A289131  a(n) = a(n-1) + 3*a(n-2) - 3*a(n-3) - 2*a(n-4) + 2*a(n-5) for n >=
 *          6, a(0) = 2, a(1) = 4, a(2) = 7, a(3) = 11, a(4) = 18, a(5) = 28.
 * https://oeis.org/A289131
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 2; even n: 7 * 2^(n/2) - 4 - 3n/2; odd n: 5 * 2^((n+1)/2) - (3n+9)/2
 * Range:     u8 n <= 10, u16 n <= 26, u32 n <= 58, u64 n <= 122,
 *            u128 n <= 250, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* the halvings fall on exactly divisible small terms: products and sums only */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 2;
    seq_t p = 1;
    if ((N & 1) == 0) {
        for (uint64_t i = 0; i < N / 2; i++) p *= (seq_t)2;
        return (seq_t)7 * p - (seq_t)4 - (seq_t)(3 * (N / 2));
    }
    for (uint64_t i = 0; i < (N + 1) / 2; i++) p *= (seq_t)2;
    return (seq_t)5 * p - (seq_t)((3 * N + 9) / 2);
}
