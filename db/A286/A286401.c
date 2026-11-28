/*
 * A286401  Positions of 0 in A286400; complement of A286402.
 * https://oeis.org/A286401
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A286400, the
 *            {1010->1}-transform of the Thue-Morse word A010060 (direct scan)
 * Range:     u8 n <= 113, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static inline int A286401_par(uint64_t x)
{
    x ^= x >> 32;
    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x ^= x >> 2;
    x ^= x >> 1;
    return (int)(x & 1);
}

seq_t a(idx_t n)
{
    uint64_t i = 0;
    uint64_t out = 0;
    uint64_t zeros = 0;
    uint64_t target = (uint64_t)n;

    if (target == 0) return (seq_t)0;

    while (zeros < target) {
        int b0 = A286401_par(i);
        int bit;
        if (b0 && !A286401_par(i + 1) && A286401_par(i + 2) && !A286401_par(i + 3)) {
            bit = 1;
            i += 4;
        } else {
            bit = b0;
            i += 1;
        }
        out++;
        if (!bit) zeros++;
    }
    return (seq_t)out;
}
