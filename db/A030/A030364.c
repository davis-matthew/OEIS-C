/*
 * A030364  Position of n-th 0 in A030363.
 * https://oeis.org/A030364
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A030363, the concatenation of
 *            base-3 expansions of F(2), F(3), F(4), ...; computed by
 *            scanning, with Fibonacci numbers kept as base-3 digit arrays
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t cap = (size_t)(8 * n + 64);
    uint8_t *p = (uint8_t *)malloc(cap);
    uint8_t *c = (uint8_t *)malloc(cap);
    uint8_t *t = (uint8_t *)malloc(cap);
    memset(p, 0, cap);
    memset(c, 0, cap);
    p[0] = 1; /* F1 */
    c[0] = 1; /* F2 */
    size_t plen = 1, clen = 1;
    idx_t pos = 0, cnt = 0;
    seq_t result = 0;

    for (;;) {
        for (size_t i = clen; i-- > 0;) {
            pos++;
            if (c[i] == 0) {
                cnt++;
                if (cnt == n) {
                    result = (seq_t)pos;
                    goto done;
                }
            }
        }
        /* next = p + c */
        size_t m = (plen > clen) ? plen : clen;
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < m; i++) {
            unsigned s = carry + (i < plen ? p[i] : 0) + (i < clen ? c[i] : 0);
            t[i] = (uint8_t)(s % 3);
            carry = s / 3;
        }
        if (carry) {
            t[i++] = (uint8_t)carry;
        }
        size_t tlen = i;
        /* rotate: p <- c, c <- t */
        uint8_t *tmp = p;
        p = c;
        c = t;
        t = tmp;
        plen = clen;
        clen = tlen;
    }
done:
    free(p);
    free(c);
    free(t);
    return result;
}
