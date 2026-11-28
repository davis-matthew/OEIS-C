/*
 * A030400  a(n)=least k such that base 4 representation of n begins at s(k),
 *          where s=A030399.
 * https://oeis.org/A030400
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-4 digits of n+1 occur starting
 *            at position k (1-based) of the digit stream s = A030399 (each j
 *            >= 1 written in base 4, digits complemented d -> 3-d,
 *            concatenated); found by streaming search with a rolling window
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n + 1;
    int L = 0;
    for (uint64_t t = m; t; t >>= 2) L++;
    uint64_t mask = (L >= 32) ? ~0ULL : ((1ULL << (2 * L)) - 1);

    uint64_t w = 0, cnt = 0;
    int len = 1;
    uint64_t hi = 4;
    for (uint64_t j = 1;; j++) {
        if (j == hi) { len++; hi *= 4; }
        uint64_t c = hi - 1 - j;   /* complemented digits of j, len digits */
        for (int i = len - 1; i >= 0; i--) {
            uint64_t d = (c >> (2 * i)) & 3;
            w = ((w << 2) | d) & mask;
            cnt++;
            if (cnt >= (uint64_t)L && w == m)
                return (seq_t)(cnt - (uint64_t)L + 1);
        }
    }
}
