/*
 * A031274  Position of n-th 4 in A031269.
 * https://oeis.org/A031274
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of
 *            base-5 representations of Fibonacci(2), Fibonacci(3), ...
 *            (A031269); computed by scanning, with Fibonacci numbers kept as
 *            base-5 digit arrays
 * Range:     u8 n <= 49, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n) {
    enum { CAP = 4096 };
    static unsigned char bufA[CAP], bufB[CAP], bufC[CAP];
    if (n == 0) return 0;
    unsigned char *prev = bufA, *cur = bufB, *nxt = bufC;
    int lp = 1, lc = 1;
    for (int i = 0; i < CAP; i++) { prev[i] = 0; cur[i] = 0; nxt[i] = 0; }
    prev[0] = 1;  /* F1 */
    cur[0] = 1;   /* F2 */
    idx_t pos = 0;
    idx_t cnt = 0;
    while (true) {
        for (int i = lc - 1; i >= 0; i--) {
            pos++;
            if (cur[i] == 4) {
                cnt++;
                if (cnt == n) return (seq_t)pos;
            }
        }
        /* nxt = prev + cur in base 5 */
        int carry = 0;
        int m = lc > lp ? lc : lp;
        int i;
        for (i = 0; i < m; i++) {
            int s = carry + (i < lc ? cur[i] : 0) + (i < lp ? prev[i] : 0);
            if (s >= 5) { s -= 5; carry = 1; } else carry = 0;
            nxt[i] = (unsigned char)s;
        }
        int ln = m;
        if (carry && ln < CAP) { nxt[ln++] = 1; }
        unsigned char *t = prev;
        prev = cur; lp = lc;
        cur = nxt; lc = ln;
        nxt = t;
    }
}
