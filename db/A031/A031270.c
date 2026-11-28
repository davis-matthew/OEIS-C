/*
 * A031270  Position of n-th 0 in A031269.
 * https://oeis.org/A031270
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A031269, the concatenation of
 *            base-5 representations of F(2), F(3), F(4), ... (computed by
 *            scanning, with Fibonacci numbers kept as base-5 digit arrays)
 * Range:     u8 n <= 44, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <string.h>

#define A031270_MAXD 20000

seq_t a(idx_t n) {
    if (n == 0) return 0;
    unsigned char bufA[A031270_MAXD];
    unsigned char bufB[A031270_MAXD];
    unsigned char *prev = bufA, *cur = bufB;
    int plen = 1, clen = 1;
    memset(bufA, 0, sizeof(bufA));
    memset(bufB, 0, sizeof(bufB));
    prev[0] = 1; /* F1 */
    cur[0] = 1;  /* F2 */
    idx_t pos = 0, cnt = 0;

    while (true) {
        for (int i = clen - 1; i >= 0; i--) {
            pos++;
            if (cur[i] == 0) {
                cnt++;
                if (cnt == n) return (seq_t)pos;
            }
        }
        /* next = prev + cur, stored into prev's buffer */
        int maxl = clen > plen ? clen : plen;
        int carry = 0;
        int i;
        for (i = 0; i < maxl || carry; i++) {
            int s = carry;
            if (i < plen) s += prev[i];
            if (i < clen) s += cur[i];
            if (s >= 5) { s -= 5; carry = 1; } else carry = 0;
            prev[i] = (unsigned char)s;
        }
        int nlen = i;
        unsigned char *t = prev; prev = cur; cur = t;
        plen = clen;
        clen = nlen;
    }
}
