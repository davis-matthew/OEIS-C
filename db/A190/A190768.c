/*
 * A190768  Positions of 1 in A190766.
 * https://oeis.org/A190768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(3k/sqrt(2)) - 3*floor(k/sqrt(2)) =
 *            1 (A190766(k) = 1); found by scanning k with exact integer sqrt
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A190768_isqrt(unsigned __int128 x) {
    unsigned __int128 r = 0;
    unsigned __int128 bit = (unsigned __int128)1 << 126;
    while (bit > x) bit >>= 2;
    while (bit != 0) {
        if (x >= r + bit) {
            x -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return r;
}

static int A190768_is_one(uint64_t k) {
    unsigned __int128 K = (unsigned __int128)k * k;
    /* floor(3k/sqrt2) = isqrt(floor(9k^2/2)); floor(k/sqrt2) = isqrt(floor(k^2/2)) */
    unsigned __int128 s1 = A190768_isqrt(K * 9 / 2);
    unsigned __int128 s2 = A190768_isqrt(K / 2);
    return (s1 - 3 * s2) == 1;
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t k = 0;
    uint64_t target = (uint64_t)n;
    while (count < target) {
        k++;
        if (A190768_is_one(k)) count++;
    }
    return (seq_t)k;
}
