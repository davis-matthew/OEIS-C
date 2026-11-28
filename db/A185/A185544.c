/*
 * A185544  Convert n to binary, use as coefficients of polynomial in
 *          GF(2)[x], apply the map f defined in A185000, write down
 *          coefficient vector of the result, highest powers first.
 * https://oeis.org/A185544
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = decimal number whose digits are the binary coefficients
 *            of f(P_n), where P_n is n written in binary as a polynomial over
 *            GF(2) and f(g) = g/x if g(0)=0, else ((x^2+1)*g+1)/x
 * Range:     u8 n <= 4, u16 n <= 16, u32 n <= 512, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

extern seq_t a(idx_t n)
{
    unsigned __int128 g = (unsigned __int128)n;
    unsigned __int128 r;
    if ((g & 1) == 0) {
        r = g >> 1;
    } else {
        r = (g << 1) ^ ((g ^ 1) >> 1);
    }
    seq_t value = 0;
    int started = 0;
    for (int i = 127; i >= 0; --i) {
        int bit = (int)((r >> i) & 1);
        if (!started) {
            if (!bit) continue;
            started = 1;
        }
        value = value * 10 + bit;
    }
    return value;
}
