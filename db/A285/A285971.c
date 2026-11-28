/*
 * A285971  Positions of 0 in A285969; complement of A285970.
 * https://oeis.org/A285971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A285969, the Thue-Morse word
 *            with each block 0110 replaced by 0; computed by scanning that
 *            word
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline unsigned char A285971_thue_bit(idx_t pos)
{
    return (unsigned char)(__builtin_popcountll((unsigned long long)(pos - 1)) & 1u);
}

seq_t a(idx_t n)
{
    idx_t pos = 1;      /* position in Thue-Morse word */
    idx_t out_count = 0;/* position in transformed word */
    idx_t ones = 0;

    while (1)
    {
        unsigned char b0 = A285971_thue_bit(pos);
        unsigned char b1 = A285971_thue_bit(pos + 1);
        unsigned char b2 = A285971_thue_bit(pos + 2);
        unsigned char b3 = A285971_thue_bit(pos + 3);
        unsigned char bit;
        if (b0 == 0 && b1 == 1 && b2 == 1 && b3 == 0)
        {
            bit = 0;
            pos += 4;
        }
        else
        {
            bit = b0;
            pos += 1;
        }
        out_count++;
        if (bit)
        {
            ones++;
            if (ones == n)
                return (seq_t)out_count;
        }
    }
}
