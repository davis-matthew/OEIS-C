/*
 * A176868  Greatest odd number that requires n Collatz (3x+1) iterations to
 *          reach 1, or zero if there is no such number.
 * https://oeis.org/A176868
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, a(5) = 5, a(n) = 0 for n in {1,2,3,4,6,8,10}; odd n >= 7: 4 a(n-2) + 1;
 *            even n >= 12: (4 a(n-3) - r)/3, r = 1, 5, 21 for n/2 == 0, 1, 2 (mod 3)
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 34, u64 n <= 66, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 401 terms through n = 400 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* the division by 3 is exact: in fixed widths it is a multiplication by
   3^-1 mod 2^128, which keeps every step exact mod 2^w */
static seq_t div3(seq_t x)
{
#ifdef __cplusplus
    return x / (seq_t)3;
#else
    unsigned __int128 inv3 = ((unsigned __int128)0xAAAAAAAAAAAAAAAAull << 64) | 0xAAAAAAAAAAAAAAABull;
    return (seq_t)((unsigned __int128)x * inv3);
#endif
}

seq_t a(idx_t n)
{
    seq_t buf[4] = {0, 0, 0, 0};
    for (idx_t i = 0; i <= n; ++i) {
        seq_t val;
        if (i == 0) val = 1;
        else if (i == 1 || i == 2 || i == 3 || i == 4 || i == 6 || i == 8 || i == 10) val = 0;
        else if (i == 5) val = 5;
        else if ((i & 1) == 0) {
            idx_t k = i >> 1;
            int r = (k % 3 == 0) ? 1 : (k % 3 == 1) ? 5 : 21;
            val = div3((seq_t)4 * buf[(i - 3) & 3] - (seq_t)r);
        } else val = (seq_t)4 * buf[(i - 2) & 3] + (seq_t)1;
        buf[i & 3] = val;
    }
    return buf[n & 3];
}
