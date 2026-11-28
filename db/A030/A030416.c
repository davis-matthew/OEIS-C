/*
 * A030416  Position of n-th 2 in A030413.
 * https://oeis.org/A030416
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A030413, the
 *            concatenation of the base-4 digits of Fibonacci numbers F(2)=1,
 *            F(3)=2, F(4)=3, ... (computed by scanning, with Fibonacci
 *            numbers kept as base-4 digit arrays)
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A030416_MAXD 8192

seq_t a(idx_t n)
{
    static uint8_t fa[A030416_MAXD], fb[A030416_MAXD], fc[A030416_MAXD];
    size_t la = 1, lb = 1, i;
    idx_t pos = 0, cnt = 0;

    for (i = 0; i < A030416_MAXD; i++) { fa[i] = 0; fb[i] = 0; }
    fa[0] = 1;   /* F2 = 1 */
    fb[0] = 2;   /* F3 = 2 */

    for (;;) {
        /* scan current number from most significant digit */
        for (i = la; i-- > 0; ) {
            pos++;
            if (fa[i] == 2) {
                cnt++;
                if (cnt == n)
                    return (seq_t)pos;
            }
        }
        /* fc = fa + fb in base 4 */
        {
            size_t lc = (la > lb) ? la : lb;
            unsigned carry = 0;
            for (i = 0; i < lc; i++) {
                unsigned s = (unsigned)fa[i] + (unsigned)fb[i] + carry;
                fc[i] = (uint8_t)(s & 3u);
                carry = s >> 2;
            }
            if (carry) { fc[lc] = (uint8_t)carry; lc++; }
            /* shift: fa <- fb, fb <- fc */
            for (i = 0; i < lb; i++) fa[i] = fb[i];
            for (; i < lc; i++) fa[i] = 0;
            la = lb;
            for (i = 0; i < lc; i++) fb[i] = fc[i];
            lb = lc;
        }
    }
}
