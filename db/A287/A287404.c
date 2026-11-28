/*
 * A287404  Positions of 2 in A287401.
 * https://oeis.org/A287404
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 3*(n-1) + 1 + p(s), where s = A287401(n) and p(0)=2,
 *            p(1)=0, p(2)=1 (position of the 2 in the blocks 012, 210, 120
 *            that the morphism produces)
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const int A287404_trans[3][3] = {
    {0, 1, 2},
    {2, 1, 0},
    {1, 2, 0}
};

static int A287404_s(idx_t n)
{
    idx_t x = n - 1;
    unsigned char digit[64];
    int len = 0;
    do {
        digit[len++] = (unsigned char)(x % 3);
        x /= 3;
    } while (x);
    int s = 0;
    for (int i = len - 1; i >= 0; --i)
        s = A287404_trans[s][digit[i]];
    return s;
}

seq_t a(idx_t n)
{
    static const int pos[3] = {2, 0, 1};
    if (n == 0) return (seq_t)0;
    int s = A287404_s(n);
    return (seq_t)3 * (seq_t)(n - 1) + (seq_t)1 + (seq_t)pos[s];
}
