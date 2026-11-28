/*
 * A030320  Least k such that the base-2 representation of n begins at s(k),
 *          where s=A030317.
 * https://oeis.org/A030320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the binary expansion of n occurs in s =
 *            A030317 starting at position k (computed by scanning the bit
 *            stream of concatenated odd numbers with a sliding window)
 * Range:     u8 n <= 63, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A030320_bitlen(idx_t x)
{
    unsigned len = 0;
    while (x)
    {
        len++;
        x >>= 1;
    }
    return len;
}

seq_t a(idx_t n)
{
    if (n == 0)
    {
        return (seq_t)0;
    }

    unsigned L = A030320_bitlen(n);
    idx_t mask = (L >= 64) ? ~(idx_t)0 : (((idx_t)1 << L) - 1);
    idx_t w = 0;       /* window of last L bits */
    idx_t k = 0;       /* number of bits consumed */
    idx_t odd = 1;

    while (1)
    {
        unsigned bl = A030320_bitlen(odd);
        for (unsigned i = bl; i-- > 0;)
        {
            unsigned bit = (unsigned)((odd >> i) & 1);
            w = ((w << 1) | bit) & mask;
            k++;
            if (k >= L && w == n)
            {
                return (seq_t)(k - L + 1);
            }
        }
        odd += 2;
    }
}
