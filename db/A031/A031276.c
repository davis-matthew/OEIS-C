/*
 * A031276  Length of n-th run of digit 0 in A031269.
 * https://oeis.org/A031276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0s in the base-5
 *            concatenation of Fibonacci numbers F(2), F(3), ... (A031269);
 *            computed by direct scan using base-5 digit-array big addition
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cap = 256;
    int *p = (int *)malloc(cap * sizeof(int));
    int *c = (int *)malloc(cap * sizeof(int));
    int *t = (int *)malloc(cap * sizeof(int));
    size_t lp = 1, lc = 1;
    p[0] = 1; /* F1 */
    c[0] = 1; /* F2 */
    idx_t cnt = 0;
    long long result = 0;
    bool found = false;

    while (!found) {
        /* scan digits of c, most significant first; runs never span numbers
           because every number's leading digit is nonzero */
        long long run = 0;
        for (size_t i = lc; i-- > 0;) {
            if (c[i] == 0) {
                run++;
            } else if (run > 0) {
                cnt++;
                if (cnt == n) { result = run; found = true; break; }
                run = 0;
            }
        }
        if (found) break;
        if (run > 0) {
            cnt++;
            if (cnt == n) { result = run; found = true; break; }
        }

        /* next = p + c */
        if (lc + 2 > cap) {
            size_t ncap = cap * 2;
            p = (int *)realloc(p, ncap * sizeof(int));
            c = (int *)realloc(c, ncap * sizeof(int));
            t = (int *)realloc(t, ncap * sizeof(int));
            cap = ncap;
        }
        size_t m = lc > lp ? lc : lp;
        int carry = 0;
        for (size_t i = 0; i < m; i++) {
            int s = carry + (i < lc ? c[i] : 0) + (i < lp ? p[i] : 0);
            if (s >= 5) { s -= 5; carry = 1; } else carry = 0;
            t[i] = s;
        }
        size_t lt = m;
        if (carry) t[lt++] = 1;

        int *tmp = p;
        p = c; lp = lc;
        c = t; lc = lt;
        t = tmp;
    }
    free(p);
    free(c);
    free(t);
    return (seq_t)result;
}
