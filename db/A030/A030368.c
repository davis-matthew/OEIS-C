/*
 * A030368  Length of n-th run of digit 0 in A030363.
 * https://oeis.org/A030368
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0s inside the base-3
 *            expansions of F(2), F(3), F(4), ... (A030363 concatenated; a run
 *            never spans two numbers). Fibonacci numbers are kept as base-3
 *            digit arrays, so any n works
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t cap = 64;
    uint8_t *prev = (uint8_t *)calloc(cap, 1);
    uint8_t *curr = (uint8_t *)calloc(cap, 1);
    uint8_t *next = (uint8_t *)calloc(cap, 1);
    size_t pl = 1, cl = 1;
    prev[0] = 1; /* F1 */
    curr[0] = 1; /* F2 */
    idx_t count = 0;
    idx_t result = 0;

    for (;;) {
        /* scan curr from most significant digit */
        idx_t run = 0;
        size_t i = cl;
        int done = 0;
        while (i > 0) {
            i--;
            if (curr[i] == 0) {
                run++;
            } else {
                if (run > 0) {
                    if (++count == n) { result = run; done = 1; break; }
                }
                run = 0;
            }
        }
        if (!done && run > 0) {
            if (++count == n) { result = run; done = 1; }
        }
        if (done) break;

        /* next = prev + curr in base 3 */
        size_t ml = (pl > cl ? pl : cl) + 1;
        if (ml + 1 > cap) {
            size_t ncap = cap * 2;
            while (ncap < ml + 1) ncap *= 2;
            uint8_t *t;
            t = (uint8_t *)calloc(ncap, 1); memcpy(t, prev, cap); free(prev); prev = t;
            t = (uint8_t *)calloc(ncap, 1); memcpy(t, curr, cap); free(curr); curr = t;
            free(next); next = (uint8_t *)calloc(ncap, 1);
            cap = ncap;
        }
        unsigned carry = 0;
        size_t k;
        for (k = 0; k < ml; k++) {
            unsigned s = carry;
            if (k < pl) s += prev[k];
            if (k < cl) s += curr[k];
            next[k] = (uint8_t)(s % 3);
            carry = s / 3;
        }
        while (ml > 1 && next[ml - 1] == 0) ml--;
        /* rotate buffers */
        uint8_t *t = prev;
        prev = curr; pl = cl;
        curr = next; cl = ml;
        next = t;
        memset(next, 0, cap);
    }

    free(prev);
    free(curr);
    free(next);
    return (seq_t)result;
}
