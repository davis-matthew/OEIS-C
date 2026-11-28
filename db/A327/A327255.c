/*
 * A327255  Positions of 1's in {A327253(n) : n > 0}.
 * https://oeis.org/A327255
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k >= 1 with A327253(k) = 1, where A327253(k) =
 *            floor(2*k*sqrt(6)) - 2*floor(k*sqrt(6)); computed by a linear
 *            scan using exact integer square roots
 * Range:     u8 n <= 127, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A327255_isqrt(unsigned __int128 x)
{
    unsigned __int128 r = 0;
    unsigned __int128 bit = (unsigned __int128)1 << 126;
    while (bit > x)
        bit >>= 2;
    while (bit != 0) {
        if (x >= r + bit) {
            x -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return (uint64_t)r;
}

static int A327255_is_one(uint64_t k)
{
    unsigned __int128 nsq = (unsigned __int128)k * (unsigned __int128)k;
    uint64_t f1 = A327255_isqrt(nsq * 6);
    uint64_t f2 = A327255_isqrt(nsq * 24);
    return (f2 - 2 * f1) == 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t k = 0;
    while (count < n) {
        k++;
        if (A327255_is_one(k))
            count++;
    }
    return (seq_t)k;
}
