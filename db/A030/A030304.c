/*
 * A030304  Least k such that the base-2 representation of n begins at s(k),
 *          where s=A030190 (or equally A030302).
 * https://oeis.org/A030304
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = least k such that the binary expansion of n equals
 *            s(k..k+L-1), where s = A030190 and L = bit length of n; found by
 *            scanning the Champernowne word with a sliding bit window
 * Range:     u8 n <= 63, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned L = 0;
    idx_t t = n;
    while (t) { L++; t >>= 1; }
    if (L == 0) L = 1;

    uint64_t mask = (L >= 64) ? ~(uint64_t)0 : (((uint64_t)1 << L) - 1);
    uint64_t w = 0;
    uint64_t pos = 0; /* bits emitted so far */

    for (uint64_t m = 0; ; ++m) {
        int len = 1;
        for (uint64_t x = m >> 1; x; x >>= 1) len++;
        for (int i = len - 1; i >= 0; --i) {
            w = (w << 1) | ((m >> i) & 1);
            pos++;
            if (pos >= L && (w & mask) == (uint64_t)n)
                return (seq_t)(pos - L);
        }
    }
}
