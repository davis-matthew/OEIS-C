/*
 * A286421  Positions of 1 in A286419; complement of A286420.
 * https://oeis.org/A286421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A286419 (the
 *            {0100->1}-transform of the Thue-Morse word); computed by
 *            scanning the transformed word
 * Range:     u8 n <= 171, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline uint8_t A286421_thue(idx_t k)
{
    uint64_t x = k;
    x ^= x >> 32;
    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x ^= x >> 2;
    x ^= x >> 1;
    return (uint8_t)(x & 1u);
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t pos = 0;
    idx_t ones = 0;
    uint8_t buf[4];
    int blen = 0;

    for (idx_t k = 0; ; ++k) {
        buf[blen++] = A286421_thue(k);
        if (blen == 4) {
            uint8_t bit;
            if (buf[0] == 0 && buf[1] == 1 && buf[2] == 0 && buf[3] == 0) {
                bit = 1;
                blen = 0;
            } else {
                bit = buf[0];
                buf[0] = buf[1];
                buf[1] = buf[2];
                buf[2] = buf[3];
                blen = 3;
            }
            ++pos;
            if (bit) {
                ++ones;
                if (ones == n) return (seq_t)pos;
            }
        }
    }
}
