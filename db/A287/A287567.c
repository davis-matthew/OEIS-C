/*
 * A287567  Positions of 0 in A287566.
 * https://oeis.org/A287567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 4*n - 3 + p(A287566(n)), where p(0)=0, p(1)=3, p(2)=2,
 *            p(3)=1 (offset of the 0 inside the n-th 4-block of A287566)
 * Range:     u8 n <= 63, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned char _A287567_map[4][4] = {
    {0, 2, 3, 1},
    {2, 3, 1, 0},
    {3, 1, 0, 2},
    {1, 0, 2, 3}
};

static unsigned char A287566_sym(idx_t n)
{
    idx_t i = n - 1;
    unsigned char s = 0;
    if (i == 0)
        return 0;
    idx_t pw = 1;
    while (pw <= i / 4)
        pw <<= 2;
    while (pw > 0) {
        unsigned char child = (unsigned char)(i / pw);
        i %= pw;
        s = _A287567_map[s][child];
        pw >>= 2;
    }
    return s;
}

seq_t a(idx_t n)
{
    static const unsigned char pos[4] = {0, 3, 2, 1};
    unsigned char s = A287566_sym(n);
    return (seq_t)n * 4 - 3 + (seq_t)pos[s];
}
