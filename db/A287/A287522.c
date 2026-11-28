/*
 * A287522  Positions of 1 in A287520.
 * https://oeis.org/A287522
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 3*(n-1) + (A287520(n)==0 ? 2 : 1), where A287520 is the
 *            fixed point of 0->012, 1->102, 2->120
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static const unsigned char A287522_map[3][3] = {
    {0, 1, 2},
    {1, 0, 2},
    {1, 2, 0}
};

static unsigned A287522_sym(idx_t n)
{
    idx_t m = n - 1;
    unsigned char digits[64];
    size_t len = 0;
    do {
        digits[len++] = (unsigned char)(m % 3);
        m /= 3;
    } while (m > 0);
    unsigned cur = 0;
    while (len--) {
        cur = A287522_map[cur][digits[len]];
    }
    return cur;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    unsigned s = A287522_sym(n);
    seq_t r = (seq_t)3 * ((seq_t)n - 1);
    r += (s == 0) ? 2 : 1;
    return r;
}
