/*
 * A030595  Least k such that base 6 representation of n begins at s(k), where
 *          s=A030588.
 * https://oeis.org/A030595
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-6 digits of n appear in the
 *            digit string s = A030588 (base-6 odd numbers concatenated)
 *            starting at position k; computed by a streaming search with a
 *            rolling digit window
 * Range:     u8 n <= 35, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t L = 0, mod = 1, t = n;
    while (t > 0) { t /= 6; ++L; mod *= 6; }
    if (L == 0) { L = 1; mod = 6; }

    idx_t w = 0;       /* last L digits as a number */
    idx_t count = 0;   /* digits consumed */
    idx_t odd;
    for (odd = 1; ; odd += 2) {
        unsigned char dg[64];
        int len = 0;
        idx_t x = odd;
        while (x > 0) { dg[len++] = (unsigned char)(x % 6); x /= 6; }
        for (int i = len - 1; i >= 0; --i) {
            w = (w * 6 + dg[i]) % mod;
            ++count;
            if (count >= L && w == n)
                return (seq_t)(count - L + 1);
        }
    }
}
