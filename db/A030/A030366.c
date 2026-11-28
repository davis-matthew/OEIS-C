/*
 * A030366  Position of n-th 2 in A030363.
 * https://oeis.org/A030366
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A030363, the base-3 digits of
 *            Fibonacci numbers F(2), F(3), ... concatenated; computed by
 *            scanning with base-3 big-digit Fibonacci addition
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A030366_MAXD 65536

seq_t a(idx_t n)
{
    static unsigned char buf[3][A030366_MAXD];
    unsigned char *cur = buf[0], *nxt = buf[1], *tmp = buf[2];
    size_t lc, ln, i;
    idx_t pos = 0, cnt = 0;

    /* digits little-endian */
    cur[0] = 1; lc = 1;   /* F2 = 1 */
    nxt[0] = 2; ln = 1;   /* F3 = 2 */

    for (;;) {
        for (i = lc; i > 0; i--) {
            pos++;
            if (cur[i - 1] == 2) {
                cnt++;
                if (cnt == n) return (seq_t)pos;
            }
        }
        /* tmp = cur + nxt */
        {
            size_t m = (lc > ln) ? lc : ln;
            unsigned carry = 0;
            for (i = 0; i < m; i++) {
                unsigned s = carry + (i < lc ? cur[i] : 0) + (i < ln ? nxt[i] : 0);
                if (s >= 3) { s -= 3; carry = 1; } else carry = 0;
                tmp[i] = (unsigned char)s;
            }
            if (carry) tmp[m++] = 1;
            {
                unsigned char *t = cur;
                cur = nxt; lc = ln;
                nxt = tmp; ln = m;
                tmp = t;
            }
        }
    }
}
