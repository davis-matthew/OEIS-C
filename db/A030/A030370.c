/*
 * A030370  Length of n-th run of digit 2 in A030363.
 * https://oeis.org/A030370
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of n-th maximal run of digit 2 in the
 *            concatenation of base-3 representations of F(2), F(3), ...
 *            (A030363)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A030370_MAXD 20000

static uint8_t A030370_p[A030370_MAXD], A030370_c[A030370_MAXD], A030370_t[A030370_MAXD];

seq_t a(idx_t n)
{
    uint8_t *prev = A030370_p, *curr = A030370_c, *tmp = A030370_t;
    size_t pl = 1, cl = 1;
    prev[0] = 1;  /* F1 */
    curr[0] = 1;  /* F2 */
    idx_t count = 0;
    idx_t run = 0;

    for (;;) {
        /* scan curr MSB first */
        for (size_t i = cl; i-- > 0;) {
            if (curr[i] == 2) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        /* next = prev + curr */
        size_t ml = (pl > cl) ? pl : cl;
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < ml; i++) {
            unsigned s = carry;
            if (i < pl) s += prev[i];
            if (i < cl) s += curr[i];
            tmp[i] = (uint8_t)(s % 3);
            carry = s / 3;
        }
        if (carry) tmp[i++] = (uint8_t)carry;
        uint8_t *old = prev;
        prev = curr; pl = cl;
        curr = tmp; cl = i;
        tmp = old;
    }
}
