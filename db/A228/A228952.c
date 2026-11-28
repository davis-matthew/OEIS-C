/*
 * A228952  A010062(2^n-1).
 * https://oeis.org/A228952
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A010062(2^n - 1), where A010062(0) = 1 and A010062(k+1) =
 *            A010062(k) + popcount(A010062(k)). Computed by direct iteration
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 27, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline uint64_t A010062_pop64(uint64_t x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return (x * 0x0101010101010101ULL) >> 56;
}

seq_t a(idx_t n) {
    uint64_t steps = ((uint64_t)1 << n) - 1;
    uint64_t x = 1;
    for (uint64_t i = 0; i < steps; ++i) {
        x += A010062_pop64(x);
    }
    return (seq_t)x;
}
