/*
 * A031073  Position of n-th 5 in A031067.
 * https://oeis.org/A031073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the concatenation of
 *            base-8 expansions of F(2), F(3), F(4), ... (A031067); computed
 *            by scanning the Fibonacci numbers
 * Range:     u8 n <= 4, u16 n <= 13, u32 n <= 45, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    static unsigned char buf[400000];
    seq_t f = 1, g = 2;          /* F2, F3 */
    idx_t pos = 0, cnt = 0;
    for (;;) {
        seq_t t = f;
        idx_t len = 0;
        while (t != 0) {
            buf[len++] = (unsigned char)(int)(t % 8);
            t = t / 8;
        }
        for (idx_t i = len; i > 0; --i) {
            pos++;
            if (buf[i - 1] == 5) {
                cnt++;
                if (cnt == n) return (seq_t)pos;
            }
        }
        seq_t h = f + g;
        f = g;
        g = h;
    }
}
