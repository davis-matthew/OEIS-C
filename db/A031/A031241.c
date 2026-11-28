/*
 * A031241  a(n)=least k such that base 5 representation of n begins at s(k),
 *          where s=A031235.
 * https://oeis.org/A031241
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-5 digits of n occur in the
 *            concatenated reversed base-5 digit stream s = A031235
 *            (0-indexed) starting at position k; computed by scanning the
 *            stream with a rolling window
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    typedef unsigned __int128 u128;
    int L = 0;
    u128 mod = 1;
    {
        idx_t t = n;
        while (t > 0) { L++; mod *= 5; t /= 5; }
    }
    if (L == 0) L = 1, mod = 5;
    u128 w = 0;
    uint64_t pos = 0;
    for (uint64_t m = 0;; m++) {
        uint64_t x = m;
        do {
            unsigned d = (unsigned)(x % 5);
            x /= 5;
            w = (w * 5 + d) % mod;
            if (pos + 1 >= (uint64_t)L && w == (u128)n && (n != 0 || pos + 1 >= 1)) {
                return (seq_t)(pos + 1 - (uint64_t)L);
            }
            pos++;
        } while (x > 0);
    }
}
