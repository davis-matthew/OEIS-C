/*
 * A165111  a(n) = A165110(n)/8.
 * https://oeis.org/A165111
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A165110(n)/8, where A165110(n) = (base-9 digits of n
 *            sorted descending) - (sorted ascending), read in base 9
 * Range:     u8 n <= 84, u16 n <= 6561, u32 n <= 6561, u64 n <= 6561,
 *            u128 n <= 6561, big any n
 * Validated: full, pass, 6562 terms through n = 6561 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A165110_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    unsigned char freq[9] = {0};
    idx_t tmp = n;
    while (tmp > 0) {
        unsigned int d = (unsigned int)(tmp % 9);
        freq[d]++;
        tmp /= 9;
    }

    seq_t asc = 0;
    seq_t desc = 0;

    for (int d = 0; d <= 8; ++d) {
        for (int k = 0; k < freq[d]; ++k)
            asc = asc * (seq_t)9 + (seq_t)d;
    }

    for (int d = 8; d >= 0; --d) {
        for (int k = 0; k < freq[d]; ++k)
            desc = desc * (seq_t)9 + (seq_t)d;
    }

    return desc - asc;
}

seq_t a(idx_t n)
{
    return A165110_a(n) / 8;
}
